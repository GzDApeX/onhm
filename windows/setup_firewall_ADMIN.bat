@echo off
rem Run as Administrator (right-click > Run as administrator).
rem Allows the phone on your private network to reach the server ports.
netsh advfirewall firewall add rule name="ONHM world 7011" dir=in action=allow protocol=TCP localport=7011 profile=private
netsh advfirewall firewall add rule name="ONHM auth 8080" dir=in action=allow protocol=TCP localport=8080 profile=private
netsh advfirewall firewall add rule name="ONHM admin 8090" dir=in action=allow protocol=TCP localport=8090 profile=private
echo Done. If your Wi-Fi/Ethernet network is set to "Public", switch it to "Private" in Windows Settings.
pause
