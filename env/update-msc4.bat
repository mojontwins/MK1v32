@echo off
rem Get msc4, the script compiler, from its repository:
rem   https://github.com/mojontwins/msc4
rem That is the only source of msc4 (every engine shares it): there is no copy
rem of the source here, only the msc4.exe in each utils\. To change msc4, change
rem it there, and then run this.
rem
rem   env\update-msc4.bat [COMMIT]
rem
rem Builds msc4.exe and copies it to every utils\ of src, games and exp that has
rem one, and notes the commit in env\msc4.commit.
rem COMMIT: that version instead of the latest one.
rem For Linux: update-msc4.sh.
rem
rem Needs git and FreeBASIC (fbc) in the PATH.

setlocal
set "URL=https://github.com/mojontwins/msc4"
for %%d in ("%~dp0..") do set "R=%%~fd"
set "T=%TEMP%\update-msc4-%RANDOM%"

git clone -q "%URL%" "%T%"
if errorlevel 1 (echo ERROR: cannot get %URL%& exit /b 1)
pushd "%T%"
if "%~1"=="" goto :build
git checkout -q %1
if errorlevel 1 goto :error

:build
fbc -x msc4.exe msc4.bas mtparser.bas cmdlineparser.bas mt5bitEsc.bas
if errorlevel 1 goto :error
if not exist msc4.exe goto :error
git rev-parse HEAD > "%R%\env\msc4.commit"

rem Only now, with the new one built, the old ones are replaced
for /r "%R%" %%f in (msc4.exe) do call :put "%%f"
popd
rmdir /s /q "%T%"
echo Done. Compile the games again: their interpreter and bytecode are msc4's.
exit /b 0

:error
popd
rmdir /s /q "%T%"
echo ERROR: msc4.exe has not been built. Nothing has changed.
exit /b 1

rem (for /r gives every folder, with or without an msc4.exe)
:put
if not exist %1 exit /b 0
copy /y msc4.exe %1 >nul
echo %~1
exit /b 0
