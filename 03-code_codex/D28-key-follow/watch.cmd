@echo off
"%USERPROFILE%\.local\share\embedded-tools\pyocd\Scripts\python.exe" -X utf8 "%~dp0watch_key.py" %*
exit /b %errorlevel%
