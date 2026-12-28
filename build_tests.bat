@echo off

echo ==================================
echo       MiniDB Week 4 Tests
echo ==================================
echo.
echo Compiling Pager Tests...
gcc -std=c11 -Wall -Wextra test_pager.c pager.c -o test_pager.exe
if errorlevel 1 goto compile_error

echo.
echo Compiling Record Tests...
gcc -std=c11 -Wall -Wextra test_records.c pager.c -o test_records.exe
if errorlevel 1 goto compile_error

echo.
echo Compiling Persistence Tests...
gcc -std=c11 -Wall -Wextra test_persistence.c pager.c -o test_persistence.exe
if errorlevel 1 goto compile_error

echo.
echo ============================
echo      Running Tests
echo ============================

echo.
echo ---------PAGER TESTS---------
test_pager.exe
if errorlevel 1 goto test_error

echo.
echo ---------RECORD TESTS---------
test_records.exe
if errorlevel 1 goto test_error

echo.
echo ---------PERSISTENCE TESTS---------
test_persistence.exe
if errorlevel 1 goto test_error

echo.
echo ================================
echo      All Tests Passed
echo ================================

pause
exit /b 0

:compile_error
echo.
echo Compilation Failed.
pause
exit /b 1

:test_error
echo.
echo One of More tests Failed.
pause
exit /b 1