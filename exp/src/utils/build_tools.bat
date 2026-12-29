@echo off
rem Rebuilds the MK1 tools whose sources gained options for the exp games
rem (FreeBASIC for Windows, fbc in PATH). The old builds ignore those options
rem without a word, so run this after updating any of these .bas:
rem
rem   ene2h        bin= screens=        (levels decompressed over the arrays)
rem   mapcnv       bin maxlocks= screens=
rem   rle44map_sp  keepempty maxlocks=  (and locks (1023): more than 16 locks)
rem   rle53map_sp  rle62map_sp          (locks (1023))
rem   sprcnv2      bin tall from= label=
rem   ts2bin       pureblack47
rem   cpcdsk cpctape                    (CPC disc and tape images)
rem
rem A tool whose .bas isn't in this folder is skipped. Then copy the .exe to
rem the utils\ of the games that use them (exp\upd_utils.bat does it for exp\).
cd /d %~dp0
if exist ene2h.bas (fbc ene2h.bas cmdlineparser.bas mtparser.bas || goto :error)
if exist mapcnv.bas (fbc mapcnv.bas || goto :error)
if exist rle44map_sp.bas (fbc rle44map_sp.bas cmdlineparser.bas mtparser.bas || goto :error)
if exist rle53map_sp.bas (fbc rle53map_sp.bas cmdlineparser.bas mtparser.bas || goto :error)
if exist rle62map_sp.bas (fbc rle62map_sp.bas cmdlineparser.bas mtparser.bas || goto :error)
if exist sprcnv2.bas (fbc sprcnv2.bas || goto :error)
if exist ts2bin.bas (fbc ts2bin.bas || goto :error)
if exist cpcdsk.bas (fbc cpcdsk.bas cmdlineparser.bas mtparser.bas || goto :error)
if exist cpctape.bas (fbc cpctape.bas cmdlineparser.bas mtparser.bas || goto :error)
echo Done: ene2h mapcnv rle44map_sp rle53map_sp rle62map_sp sprcnv2 ts2bin cpcdsk cpctape
goto :eof

:error
echo ERROR
exit /b 1
