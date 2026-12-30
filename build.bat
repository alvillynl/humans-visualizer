@echo off
chcp 65001 >nul
echo Build project...
python scripts\build.py
if %errorlevel% neq 0 (
    echo Error building
    pause
    exit /b 1
)
echo Complete
pause
