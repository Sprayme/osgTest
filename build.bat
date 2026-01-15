@echo off
echo "4444"
set build_opt=
if "%1"=="" (
	set build_opt="empoty"
) else (
	set build_opt=%1
)   
echo "%1"
echo "%build_opt%"