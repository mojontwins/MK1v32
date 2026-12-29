@echo off
rem Copies the MK1 tools of src\utils to exp\src\utils (all of them) and to the
rem utils\ of every game of exp\ (only the files that game already has; not
rem Julifrustris, which is left out of v3.2 exp for now).
rem
rem   upd_utils.bat              every tool
rem   upd_utils.bat ene2h        only ene2h.* (after src\utils\build_tools.bat, say)
cd /d %~dp0
set P=%1
if "%P%"=="" set P=*
for %%f in (..\src\utils\%P%.*) do copy /y %%f src\utils\ > nul
for /d %%g in (*) do if exist %%g\utils if /i not "%%g"=="src" if /i not "%%g"=="julifrustris" call :game %%g
for /d %%g in (ramiros\games\*) do if exist %%g\utils call :game %%g
echo Done
goto :eof

:game
for %%f in (..\src\utils\%P%.*) do if exist %1\utils\%%~nxf copy /y %%f %1\utils\ > nul
goto :eof
