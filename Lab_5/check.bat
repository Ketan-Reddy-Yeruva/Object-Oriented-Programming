@echo off
setlocal enabledelayedexpansion

set QNO=Q1
set SOURCE_FILE=
for %%f in (*.cpp) do (
    set SOURCE_FILE=%%f
    goto :found
)
:found

if "%SOURCE_FILE%"=="" (
    echo Error: No .cpp file found in the current directory.
    exit /b 1
)

set ROLL=STUDENT
for /f "tokens=2 delims==" %%a in ('findstr "YOUR_ROLL_NUMBER" "%SOURCE_FILE%"') do (
    set tmp=%%a
    set tmp=!tmp:"=!
    set tmp=!tmp:;=!
    set tmp=!tmp: =!
    set tmp=!tmp:	=!
    if not "!tmp!"=="" set ROLL=!tmp!
)
if "!ROLL!"=="STUDENT" (
    for /f %%a in ('findstr /r "CS[0-9A-Z]*" "%SOURCE_FILE%"') do (
        set ROLL=%%a
        goto :roll_found
    )
)
:roll_found

set EXECUTABLE=submission.exe
set ROOT_DIR=%cd%

echo --- Compiling %SOURCE_FILE% ---
g++ %SOURCE_FILE% -std=c++17 -o %EXECUTABLE%
if %ERRORLEVEL% neq 0 (
    echo Error: Compilation failed.
    exit /b 1
)
echo Compilation successful.
echo.

set PASSED=0
set TOTAL=0

for %%t in (testcases\%QNO%\input\input*.txt) do (
    set /a TOTAL+=1
    set TESTCASE=%%~ft
    set TEST_FILENAME=%%~nxt
    set TEST_NUM=!TEST_FILENAME:input=!
    set TEST_NUM=!TEST_NUM:.txt=!
    set EXPECTED_FILENAME=!TEST_FILENAME:input=output!

    set SANDBOX=sandbox_!TEST_NUM!
    if exist !SANDBOX! rd /s /q !SANDBOX!
    md !SANDBOX!
    copy %EXECUTABLE% !SANDBOX!\submission.exe >nul

    set INPUT_CSV_DIR=%ROOT_DIR%\testcases\%QNO%\input_csv
    if exist !INPUT_CSV_DIR! (
        md !SANDBOX!\testcases\%QNO%\input_csv
        copy !INPUT_CSV_DIR!\*.csv !SANDBOX!\testcases\%QNO%\input_csv\ >nul 2>&1
    )

    set IS_CSV=0
    set /p FIRST_LINE=<"!TESTCASE!"
    if "!FIRST_LINE!"=="P3" set IS_CSV=1

    if !IS_CSV! equ 1 (
        md !SANDBOX!\actual_output\%QNO%\CSV\%ROLL%
    )

    cd !SANDBOX!
    submission.exe < "!TESTCASE!" > stdout.txt 2> stderr.txt
    set RUN_ERROR=%ERRORLEVEL%
    cd !ROOT_DIR!

    set VERDICT=Wrong Answer
    if !RUN_ERROR! neq 0 (
        set VERDICT=Runtime Error
    ) else if !IS_CSV! equ 1 (
        set EXPECTED_CSV=testcases\%QNO%\output_csv\!EXPECTED_FILENAME:.txt=.csv!
        set ACTUAL_CSV=
        for /r !SANDBOX! %%c in (*.csv) do (
            echo %%c | findstr /v "input_csv" >nul
            if !ERRORLEVEL! equ 0 (
                set ACTUAL_CSV=%%c
                goto :compare_csv
            )
        )
        :compare_csv
        if "!ACTUAL_CSV!"=="" (
            set VERDICT=Wrong Answer (No CSV generated)
        ) else (
            fc /w "!ACTUAL_CSV!" "%ROOT_DIR%\!EXPECTED_CSV!" >nul
            if !ERRORLEVEL! equ 0 (
                set VERDICT=PASSED
                set /a PASSED+=1
            )
        )
    ) else (
        set EXPECTED_STDOUT=testcases\%QNO%\output\!EXPECTED_FILENAME!
        fc /w !SANDBOX!\stdout.txt "%ROOT_DIR%\!EXPECTED_STDOUT!" >nul
        if !ERRORLEVEL! equ 0 (
            set VERDICT=PASSED
            set /a PASSED+=1
        )
    )

    echo Test !TEST_NUM!: !VERDICT!
    
    if "!VERDICT!"=="PASSED" (
        rd /s /q !SANDBOX!
    ) else (
        echo   [!] Results preserved in !SANDBOX!\ for manual inspection.
    )
)

echo.
echo --- Results: !PASSED!/!TOTAL! Passed ---
if exist %EXECUTABLE% del %EXECUTABLE%
pause
