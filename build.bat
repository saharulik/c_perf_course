echo off
cls
set "arg1=%1"
echo on
@if "%arg1%"=="debug" ( goto :debug ) else ( goto :release )

:debug
@echo Debug
clang-cl .\source\main.cpp -o main -I .\source\library\ /Z7 -D DEBUG_INFO -D WINDOWS -std:c++20 -W4
@goto :end


:release
@echo Release
clang-cl .\source\main.cpp -o main -I .\source\library\ -D WINDOWS -std:c++20 -W4

:end