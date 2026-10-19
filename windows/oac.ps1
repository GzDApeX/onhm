# OAC server control + auto-update from GitHub (GzDApeX/onhm). Source of truth: windows/oac.ps1
# in the repo; scripts/deploy.sh on the Mac installs it to C:\OAC_SERVER\deploy\oac.ps1.
#   oac.ps1 update   (default) fetch; if new commits: test in a staging checkout, then stop -> fast-forward -> start.
#                    Also restarts the server if it isn't running (watchdog), so this covers boot too.
#   oac.ps1 start | stop | restart | status
#   'stop' also pauses update + watchdog (deploy\paused) so the server stays off; 'start' resumes.
# Layout: C:\OAC_SERVER\repo (git clone, don't edit by hand), deploy\ (this script, key, update.log).
# Per-PC state stays inside the clone but is git-ignored: server\config.json, server\data\ocserver.sqlite3,
# server\logs\, windows\logs_server.out - a pull never touches them.
param([ValidateSet('update', 'start', 'stop', 'restart', 'status')][string]$Action = 'update')
# Not 'Stop': Windows PowerShell 5.1 turns any stderr line from git/python (unittest's progress
# dots, git's notes) into a terminating error under 'Stop'. Failures are checked via exit codes.
$ErrorActionPreference = 'Continue'

$Root     = 'C:\OAC_SERVER'
$Deploy   = "$Root\deploy"
$Repo     = "$Root\repo"
$Staging  = "$Deploy\staging"
$Python   = 'C:\Program Files\Python312\python.exe'
$Git      = 'C:\Program Files\Git\cmd\git.exe'
$Log      = "$Deploy\update.log"
$BadFile  = "$Deploy\bad_commit.txt"
$Paused   = "$Deploy\paused"
$AuthPort = 8080   # the client's web login; see Request-Handover
$Settings = Get-Content "$Deploy\settings.json" -Raw | ConvertFrom-Json
$Branch   = $Settings.branch
$Sub      = $Settings.server_subdir
# The running server watches for this file (server/ocserver/handover.py, cfg.handover_file).
$Handover = "$Repo\$Sub\logs\handover.request"

$env:Path = "C:\Program Files\Git\usr\bin;C:\Program Files\Git\cmd;C:\Program Files\Python312;$env:Path"
$env:GIT_SSH_COMMAND = "ssh -i C:/OAC_SERVER/deploy/id_ed25519 -o IdentitiesOnly=yes -o UserKnownHostsFile=C:/OAC_SERVER/deploy/known_hosts -o BatchMode=yes"
$env:GIT_TERMINAL_PROMPT = '0'

function Write-Log($msg) {
    $line = '{0:yyyy-MM-dd HH:mm:ss}  {1}' -f (Get-Date), $msg
    Add-Content -Path $Log -Value $line -Encoding utf8
    Write-Output $line
    if ((Get-Item $Log).Length -gt 1MB) {
        Get-Content $Log -Tail 2000 | Set-Content "$Log.tmp" -Encoding utf8
        Move-Item "$Log.tmp" $Log -Force
    }
}

# git with safe.directory so it works as SYSTEM (scheduled task) and as the user.
function Invoke-Git {
    $out = & $Git -c safe.directory=* -C $Repo @args 2>&1
    if ($LASTEXITCODE -ne 0) { throw "git $($args -join ' ') failed: $out" }
    $out
}

function Test-Listening($port) {
    [bool](Get-NetTCPConnection -LocalPort $port -State Listen -ErrorAction SilentlyContinue)
}

function Test-Running { Test-Listening 7011 }

function Get-ServerPids {
    @(Get-CimInstance Win32_Process -Filter "Name='python.exe'" |
        Where-Object { $_.CommandLine -like '*ocserver --config*' } | ForEach-Object { $_.ProcessId })
}

# Kills the given server processes, or all of them and waits for the port to close.
function Stop-Server($ids) {
    $all = $null -eq $ids
    if ($all) { $ids = Get-ServerPids }
    foreach ($id in $ids) {
        Stop-Process -Id $id -Force -ErrorAction SilentlyContinue
        [void](Write-Log "stopped server pid $id")
    }
    if ($all) { for ($i = 0; $i -lt 20 -and (Test-Running); $i++) { Start-Sleep -Milliseconds 500 } }
}

# A restart drops every player, and the client reconnects at once: its web login
# (getconsumedinfo on $AuthPort) must find a server, or the client crashes (null LGM in
# ReturnToLogin@100255dc4, see server/ocserver/handover.py). So the running server is asked to
# close its ports while keeping its players; the caller starts the new one and only then kills
# the returned pids. A server too old to answer is stopped outright (returns nothing).
function Request-Handover {
    $old = @(Get-ServerPids)
    if (-not $old.Count) { return }
    Set-Content $Handover (Get-Date -Format s)
    for ($i = 0; $i -lt 40 -and ((Test-Path $Handover) -or (Test-Running)); $i++) { Start-Sleep -Milliseconds 250 }
    if ((Test-Path $Handover) -or (Test-Running)) {
        Remove-Item $Handover -ErrorAction SilentlyContinue
        [void](Write-Log 'server did not hand over its ports; stopping it')
        Stop-Server
        return
    }
    [void](Write-Log "server pid $($old -join ',') freed its ports; its players stay on it until the new one is up")
    $old
}

# Returns $true/$false only: Write-Log also writes to the output stream, which would otherwise
# become part of the return value (and make a failed start look truthy).
function Start-Server {
    if (Test-Running) { return $true }
    $dir = "$Repo\$Sub"
    $out = "$Repo\windows\logs_server.out"
    # First run seeds the per-PC files from the committed templates (same as windows\start_server.bat).
    if (-not (Test-Path "$dir\config.json")) { Copy-Item "$dir\config.windows.json" "$dir\config.json" }
    # Add settings that are new in config.windows.json; existing keys in config.json are kept.
    & $Python "$Repo\windows\merge_config.py" 2>&1 | ForEach-Object { [void](Write-Log "$_") }
    if (-not (Test-Path "$dir\data\ocserver.sqlite3")) { Copy-Item "$dir\data\ocserver.seed.sqlite3" "$dir\data\ocserver.sqlite3" }
    New-Item -ItemType Directory -Force "$dir\logs\captures" | Out-Null
    # The server opens its log itself (--log-file): a `cmd /c ... >> $out` redirect locks the file,
    # and during a handover the old server still has it open. Both append with shared access.
    $cmd = "`"$Python`" -m ocserver --config config.json --host 0.0.0.0 --log-file `"$out`""
    $line = "[{0:yyyy-MM-dd HH:mm:ss}] starting ONHM server at {1}" -f (Get-Date), (Invoke-Git rev-parse --short HEAD)
    try {
        $w = New-Object IO.StreamWriter([IO.File]::Open($out, 'Append', 'Write', 'ReadWrite'))
        $w.WriteLine($line); $w.Close()
    } catch { [void](Write-Log "could not write to ${out}: $($_.Exception.Message)") }
    # Win32_Process.Create detaches from the scheduled task's job, so the server outlives the task run.
    $r = Invoke-CimMethod Win32_Process -MethodName Create -Arguments @{ CommandLine = $cmd; CurrentDirectory = $dir }
    if ($r.ReturnValue -ne 0) { [void](Write-Log "start failed: Win32_Process.Create returned $($r.ReturnValue)"); return $false }
    for ($i = 0; $i -lt 60 -and -not (Test-Running); $i++) { Start-Sleep -Milliseconds 500 }
    if (-not (Test-Running)) {
        [void](Write-Log "server did not open port 7011 within 30s; see repo\windows\logs_server.out")
        return $false
    }
    # The web login port opens just after the world port; a handed-over server is only killed
    # once both are up.
    for ($i = 0; $i -lt 20 -and -not (Test-Listening $AuthPort); $i++) { Start-Sleep -Milliseconds 250 }
    [void](Write-Log "server up (pid $($r.ProcessId))")
    return $true
}

# Runs every tests\test_*.py in the given server folder; returns failing file names.
function Invoke-Tests($serverDir) {
    $failed = @()
    $tests = @(Get-ChildItem "$serverDir\tests\test_*.py" -ErrorAction SilentlyContinue)
    # A broken staging checkout must not pass (no tests) or fail (no tests dir) the commit.
    if (-not $tests.Count) { throw "no tests found in $serverDir\tests; staging checkout incomplete" }
    foreach ($t in $tests) {
        Push-Location $serverDir
        try { $out = & $Python -m unittest discover -s tests -p $t.Name 2>&1 | Out-String } finally { Pop-Location }
        if ($LASTEXITCODE -ne 0) { $failed += $t.Name; Write-Log "  FAIL $($t.Name): $(($out -split "`n" | Select-Object -Last 15) -join ' | ')" }
    }
    $failed
}

function Update-Server {
    # Paused by stop_server.bat: keep the server off. The task runs as SYSTEM, so this also stops
    # a server that a non-elevated 'oac.ps1 stop' could not kill.
    if (Test-Path $Paused) { if (Test-Running) { Stop-Server }; return }
    if (-not $Settings.repo_url) { throw 'deploy\settings.json has no repo_url yet' }
    Invoke-Git fetch --quiet origin $Branch | Out-Null
    $local  = (Invoke-Git rev-parse HEAD).Trim()
    $remote = (Invoke-Git rev-parse "origin/$Branch").Trim()

    $bad = if (Test-Path $BadFile) { (Get-Content $BadFile -Raw).Trim() } else { '' }
    if ($local -eq $remote -or $bad -eq $remote) {
        if (-not (Test-Running)) { Write-Log 'server not running; starting (watchdog)'; [void](Start-Server) }
        return
    }
    $range = "$($local.Substring(0,8))..$($remote.Substring(0,8))"
    Write-Log "new commits $range"
    Invoke-Git log --oneline "$local..$remote" | ForEach-Object { Write-Log "  $_" }

    # Changes outside the server folder (RE notes, docs, client tools) need no restart.
    & $Git -c safe.directory=* -C $Repo diff --quiet $local $remote -- $Sub
    if ($LASTEXITCODE -eq 0) {
        Invoke-Git merge --ff-only --quiet $remote | Out-Null
        Write-Log 'no server changes; fast-forwarded without restart'
        return
    }

    # Test the new code in a throwaway checkout while the old server keeps running.
    if (Test-Path $Staging) { & $Git -c safe.directory=* -C $Repo worktree remove --force $Staging 2>$null; Remove-Item -Recurse -Force $Staging -ErrorAction SilentlyContinue }
    & $Git -c safe.directory=* -C $Repo worktree prune 2>$null
    Invoke-Git worktree add --detach --quiet $Staging $remote | Out-Null
    try {
        Write-Log 'running tests on new code'
        $failed = @(Invoke-Tests "$Staging\$Sub")
    } finally {
        & $Git -c safe.directory=* -C $Repo worktree remove --force $Staging 2>$null
    }
    if ($failed.Count) {
        Set-Content $BadFile $remote
        Write-Log "tests failed ($($failed -join ', ')); staying on $($local.Substring(0,8)). Push a fix and it will retry."
        return
    }

    $old = @(Request-Handover)
    Invoke-Git merge --ff-only --quiet $remote | Out-Null
    if (Start-Server) {
        Stop-Server $old
        Remove-Item $BadFile -ErrorAction SilentlyContinue
        Write-Log "updated to $($remote.Substring(0,8))"
    } else {
        Write-Log "new code failed to start; rolling back to $($local.Substring(0,8))"
        Stop-Server
        Invoke-Git reset --hard --quiet $local | Out-Null
        Set-Content $BadFile $remote
        [void](Start-Server)
    }
}

# One run at a time. The scheduled task runs as SYSTEM; a normal user may be unable to open the
# lock SYSTEM created, and must then not touch the repo or staging: on 2026-10-17 a manual run
# without the lock deleted the task's staging checkout mid-test and a good commit was marked bad.
# Without the lock, start/stop only set or clear the pause flag; the task acts on it within a minute.
$mutex = $null; $locked = $false
try { $mutex = New-Object System.Threading.Mutex($false, 'Global\OAC_SERVER_UPDATE'); $locked = $mutex.WaitOne(0) } catch { }
if (-not $locked -and $Action -in 'update', 'restart') {
    Write-Output 'oac.ps1: another run holds the lock (or it is not accessible); run the "OAC Server AutoUpdate" task instead'
    exit 0
}
try {
    switch ($Action) {
        'update'  { Update-Server }
        'start'   {
            Remove-Item $Paused -ErrorAction SilentlyContinue
            if ($locked) { [void](Start-Server) } else { Write-Output 'resumed; the updater task starts the server within a minute' }
        }
        'stop'    {
            Set-Content $Paused (Get-Date -Format s)
            if ($locked) { Stop-Server } else { Write-Output 'paused; the updater task stops the server within a minute' }
        }
        'restart' {
            Remove-Item $Paused -ErrorAction SilentlyContinue
            $old = @(Request-Handover)
            [void](Start-Server)
            Stop-Server $old
        }
        'status'  {
            Write-Output ("running: {0}" -f (Test-Running))
            if (Test-Path $Paused) { Write-Output 'paused:  yes (stop_server.bat); start_server.bat resumes' }
            Write-Output ("commit:  {0}" -f (Invoke-Git log -1 --format='%h %s (%cr)'))
            if (Test-Path $BadFile) { Write-Output ("skipped bad commit: {0}" -f (Get-Content $BadFile)) }
        }
    }
} catch {
    Write-Log "ERROR: $($_.Exception.Message)"
    exit 1
} finally {
    if ($locked) { $mutex.ReleaseMutex() }
}
