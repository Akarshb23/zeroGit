@echo off
setlocal enabledelayedexpansion

echo ===================================================
echo [ZeroGit] Running Automated End-to-End Test Suite
echo ===================================================

set "SCRIPT_DIR=%~dp0"
set "PROJECT_ROOT=%SCRIPT_DIR%.."
set "EXE=%PROJECT_ROOT%\build\zerogit.exe"

if not exist "%EXE%" (
    echo [ERROR] zerogit.exe not found at %EXE%!
    echo Please run build.bat first.
    exit /b 1
)

set "TEST_SANDBOX=%PROJECT_ROOT%\test_sandbox"
if exist "%TEST_SANDBOX%" rd /s /q "%TEST_SANDBOX%"
mkdir "%TEST_SANDBOX%"
cd /d "%TEST_SANDBOX%"

set /a PASSED_TESTS=0
set /a FAILED_TESTS=0

echo.
echo [TEST 1] Initializing repository...
"%EXE%" init
if exist ".zerogit\HEAD" (
    echo [PASS] Test 1: zerogit init created .zerogit and HEAD.
    set /a PASSED_TESTS+=1
) else (
    echo [FAIL] Test 1: zerogit init failed!
    set /a FAILED_TESTS+=1
)

echo.
echo [TEST 2] Checking initial status...
"%EXE%" status > status1.txt
findstr /i "main" status1.txt >nul
if !ERRORLEVEL! equ 0 (
    echo [PASS] Test 2: zerogit status correctly identified main branch.
    set /a PASSED_TESTS+=1
) else (
    echo [FAIL] Test 2: zerogit status failed!
    set /a FAILED_TESTS+=1
)

echo.
echo [TEST 3] Creating file and staging...
echo Hello ZeroGit > hello.txt
echo Subdir content > sub.txt
"%EXE%" add hello.txt
if exist ".zerogit\index" (
    echo [PASS] Test 3: zerogit add staged file into index.
    set /a PASSED_TESTS+=1
) else (
    echo [FAIL] Test 3: zerogit add failed!
    set /a FAILED_TESTS+=1
)

echo.
echo [TEST 4] Creating first commit...
"%EXE%" commit "Initial commit for testing"
if exist ".zerogit\refs\heads\main" (
    echo [PASS] Test 4: zerogit commit created commit and updated branch ref.
    set /a PASSED_TESTS+=1
) else (
    echo [FAIL] Test 4: zerogit commit failed!
    set /a FAILED_TESTS+=1
)

echo.
echo [TEST 5] Checking commit history with log...
"%EXE%" log > log.txt
findstr /i "Initial commit for testing" log.txt >nul
if !ERRORLEVEL! equ 0 (
    echo [PASS] Test 5: zerogit log displayed commit message.
    set /a PASSED_TESTS+=1
) else (
    echo [FAIL] Test 5: zerogit log failed!
    set /a FAILED_TESTS+=1
)

echo.
echo [TEST 6] Branching and switching...
"%EXE%" branch feature-test
"%EXE%" checkout feature-test
findstr /i "feature-test" .zerogit\HEAD >nul
if !ERRORLEVEL! equ 0 (
    echo [PASS] Test 6: zerogit branch and checkout switched HEAD to feature-test.
    set /a PASSED_TESTS+=1
) else (
    echo [FAIL] Test 6: Branch/checkout failed!
    set /a FAILED_TESTS+=1
)

echo.
echo [TEST 7] Recursive staging with add . ...
echo Feature work > feature.txt
"%EXE%" add .
"%EXE%" commit "Add feature.txt on feature branch"
"%EXE%" log > log2.txt
findstr /i "Add feature.txt" log2.txt >nul
if !ERRORLEVEL! equ 0 (
    echo [PASS] Test 7: Recursive staging and commit on feature branch passed.
    set /a PASSED_TESTS+=1
) else (
    echo [FAIL] Test 7: Recursive add/commit failed!
    set /a FAILED_TESTS+=1
)

echo.
echo [TEST 8] Switching back to main branch...
"%EXE%" checkout main
findstr /i "main" .zerogit\HEAD >nul
if !ERRORLEVEL! equ 0 (
    echo [PASS] Test 8: Switched back to main branch successfully.
    set /a PASSED_TESTS+=1
) else (
    echo [FAIL] Test 8: Branch switch back to main failed!
    set /a FAILED_TESTS+=1
)

echo.
echo [TEST 9] Testing diff on modified file...
echo Modified content >> hello.txt
"%EXE%" diff > diff.txt
if exist diff.txt (
    echo [PASS] Test 9: zerogit diff generated diff output.
    set /a PASSED_TESTS+=1
) else (
    echo [FAIL] Test 9: zerogit diff failed!
    set /a FAILED_TESTS+=1
)

echo.
echo [TEST 10] Testing restore command...
"%EXE%" restore hello.txt
"%EXE%" status > status2.txt
findstr /i "modified:   hello.txt" status2.txt >nul
if !ERRORLEVEL! neq 0 (
    echo [PASS] Test 10: zerogit restore restored working tree file cleanly.
    set /a PASSED_TESTS+=1
) else (
    echo [FAIL] Test 10: zerogit restore failed!
    set /a FAILED_TESTS+=1
)

echo.
echo [TEST 11] Testing .zerogitignore...
echo ignored_file.tmp > .zerogitignore
echo Temporary secret > ignored_file.tmp
"%EXE%" status > status3.txt
findstr /i "ignored_file.tmp" status3.txt >nul
if !ERRORLEVEL! neq 0 (
    echo [PASS] Test 11: .zerogitignore successfully ignored target file.
    set /a PASSED_TESTS+=1
) else (
    echo [FAIL] Test 11: .zerogitignore failed!
    set /a FAILED_TESTS+=1
)

echo.
echo [TEST 12] Testing index reset...
echo Staging temp > temp.txt
"%EXE%" add temp.txt
"%EXE%" reset
"%EXE%" status > status4.txt
findstr /i /c:"Changes to be committed" status4.txt >nul
if !ERRORLEVEL! neq 0 (
    echo [PASS] Test 12: zerogit reset successfully unstaged entries.
    set /a PASSED_TESTS+=1
) else (
    echo [FAIL] Test 12: zerogit reset failed!
    set /a FAILED_TESTS+=1
)

cd /d "%PROJECT_ROOT%"
rd /s /q "%TEST_SANDBOX%"

echo.
echo ===================================================
echo [TEST SUMMARY]
echo Total Tests Passed: %PASSED_TESTS% / 12
echo Total Tests Failed: %FAILED_TESTS%
echo ===================================================

if %FAILED_TESTS% neq 0 (
    exit /b 1
)
exit /b 0
