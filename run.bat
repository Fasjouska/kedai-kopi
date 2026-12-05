@echo off
cd /d "%~dp0"
call build.bat
if %errorlevel% neq 0 exit /b %errorlevel%
menengah_coffee.exe
