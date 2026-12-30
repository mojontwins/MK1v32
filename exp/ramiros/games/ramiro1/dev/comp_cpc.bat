@echo off
rem The CPC build: comp.bat cpc (comp_cpc.sh does the same with comp.sh)
rem   comp_cpc.bat [justcompile]
cd /d %~dp0
call comp.bat cpc %1
