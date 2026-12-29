@echo off
rem MK1 v3.2 exp: the vanilla libraries (..\..\lib) plus cpcdirty, the CPC
rem backend without superbuffer (CPC_DIRTY). Run it from exp\lib.
pushd ..\..\lib
call updatelib.bat
popd
copy cpcdirty\cpcdirty.lib c:\z88dk10-orig\lib\clibs\
copy cpcdirty\cpcdirty.h c:\z88dk10-orig\include\
