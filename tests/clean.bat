@echo off
REM ============================================================================
REM Clean Build Artifacts - Hanoi Tower Tests
REM ============================================================================
REM This script removes all build artifacts and temporary files.
REM ============================================================================

echo.
echo Cleaning test build artifacts...
echo.

REM Remove build directory
if exist "build" (
    echo Removing build directory...
    rmdir /s /q build
)

REM Remove executable
if exist "run_tests.exe" (
    echo Removing executable...
    del /q run_tests.exe
)

REM Remove PDB files
if exist "run_tests.pdb" (
    echo Removing debug files...
    del /q run_tests.pdb
)

REM Remove engine.dll copy
if exist "engine.dll" (
    echo Removing engine.dll copy...
    del /q engine.dll
)

REM Remove Visual Studio temporary files
if exist "*.obj" del /q *.obj
if exist "*.ilk" del /q *.ilk
if exist "*.exp" del /q *.exp
if exist "*.lib" del /q *.lib

echo.
echo Clean complete!
echo.

pause

