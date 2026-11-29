
@echo off
setlocal EnableExtensions EnableDelayedExpansion

rem Usage: run_suite.bat <folder_with_in_and_out_files> <executable>

if "%~2"=="" (
    echo Usage: %~nx0 ^<folder_with_in_and_out_files^> ^<executable^> 1>&2
    exit /b 1
)

if not "%~3"=="" (
    echo Usage: %~nx0 ^<folder_with_in_and_out_files^> ^<executable^> 1>&2
    exit /b 1
)

set "folder=%~1"
set "executable=%~2"

if not exist "%folder%\" (
    echo Error: '%folder%' is not a valid directory. 1>&2
    exit /b 1
)

if not exist "%executable%" (
    echo Error: '%executable%' was not found. 1>&2
    exit /b 1
)

set /a pass_count=0
set /a fail_count=0
set /a found_count=0

for %%F in ("%folder%\*.in") do (
    if exist "%%~F" (
        set /a found_count+=1

        set "testname=%%~nF"
        set "out_file=%folder%\!testname!.out"
        set "actual_file=%folder%\!testname!.actual"
        set "args_file=%folder%\!testname!.args"

        if not exist "!out_file!" (
            echo Warning: expected output file '!out_file!' not found, skipping '!testname!'.
        ) else (
            set "args="

            if exist "!args_file!" (
                set /p "args="<"!args_file!"
            )

            "%executable%" !args! < "%%~F" > "!actual_file!" 2>&1

            fc /b "!out_file!" "!actual_file!" > nul 2>&1

            if !errorlevel! equ 0 (
                echo !testname! passed!
                set /a pass_count+=1
            ) else (
                echo !testname! failed!
                fc "!out_file!" "!actual_file!"
                set /a fail_count+=1
            )
        )
    )
)

if !found_count! equ 0 (
    echo No .in files found in '%folder%'.
)

echo.
echo Summary: !pass_count! passed, !fail_count! failed.

exit /b 0
