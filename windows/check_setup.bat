@echo off
rem Read-only checks: Python, OpenSSL, this PC's IP, and the test suite.
echo === Python ===
python --version || echo MISSING: install Python 3.10+ from python.org and tick "Add to PATH"
echo.
echo === OpenSSL ===
if defined ONHM_OPENSSL ("%ONHM_OPENSSL%" version) else (where openssl && openssl version)
if exist "C:\Program Files\Git\usr\bin\openssl.exe" echo Found Git for Windows OpenSSL (used automatically)
echo.
echo === IPv4 addresses (one must be 192.168.0.26) ===
ipconfig | findstr /R /C:"IPv4"
echo.
echo === Tests ===
cd /d "%~dp0..\server"
for %%f in (tests\test_*.py) do (
  echo %%~nxf
  python -m unittest discover -s tests -p %%~nxf 2>&1 | findstr /R /C:"^OK" /C:"FAILED" /C:"Error"
)
pause
