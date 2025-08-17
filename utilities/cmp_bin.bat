@echo off
setlocal enabledelayedexpansion

:: === CONFIGURATION ===
set "ASM_PROGRAM=C:\Program Files\NASM\nasm.exe"
set "CMP_PROGRAM=fc.exe"
set "PROGRAM=C:\Users\sahar\Projects\c_perf_course\build\source\main.exe"
set "ASSET_DIRECTORY=C:\Users\sahar\Projects\c_perf_course\assets"
set "BUILD_DIRECTORY=C:\Users\sahar\Projects\c_perf_course\build"
set "ASM_EXTENSION=asm"
set "OUT_EXTENSION=out"
set "EXTENSION="

pushd "%BUILD_DIRECTORY%"

:: === SCRIPT ===

:: Create bin asset
for /R "%ASSET_DIRECTORY%" %%F in (*.%ASM_EXTENSION%) do (
    echo Running %ASM_PROGRAM% on "%%F"
    "%ASM_PROGRAM%" "%%F"
)

:: Create out from bin
for /R "%ASSET_DIRECTORY%" %%F in (*.%EXTENSION%) do (
    echo Running %PROGRAM% on "%%F"
    "%PROGRAM%" "%%F"
)

:: Create out_bin from out
for /R "%BUILD_DIRECTORY%" %%F in (*.%ASM_EXTENSION%) do (
    echo Running %ASM_PROGRAM% on "%%F"
    "%ASM_PROGRAM%" "%%F"
)

:: Cmp out_bin and bin
for /R "%BUILD_DIRECTORY%" %%F in (*.%OUT_EXTENSION%) do (
    set "filename=%%~nF"
    for /R "%ASSET_DIRECTORY%" %%G in (!filename!) do (
        echo Compare %CMP_PROGRAM% on "%%~nxF" and "%%~nxG"
        "%CMP_PROGRAM%" "%%F" "%%G"
    )
)