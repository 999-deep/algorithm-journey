@echo off
chcp 65001 >nul
cd /d "%~dp0"
where node >nul 2>nul
if errorlevel 1 goto missing
where python >nul 2>nul
if errorlevel 1 goto missing
where git >nul 2>nul
if errorlevel 1 goto missing
if not exist "node_modules\katex\package.json" (
    call npm.cmd install --no-audit --no-fund
    if errorlevel 1 goto finished
)
node tools\sync-notes.js %*
goto finished
:missing
echo Please install Node.js, Python and Git before syncing.
:finished
pause
