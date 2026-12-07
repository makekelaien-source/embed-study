@echo off
"%USERPROFILE%\.local\share\embedded-tools\pyocd\Scripts\python.exe" -X utf8 "%~dp0key_flash.py" --flash
exit /b %errorlevel%
