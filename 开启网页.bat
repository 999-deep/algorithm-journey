@echo off
cd /d "%~dp0"
start "" /min python "%~dp0serve.py" 8000 0.0.0.0
timeout /t 1 >nul
echo Open: http://localhost:8000