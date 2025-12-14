@echo off
REM ============================================================================
REM Build and Run Tests - Hanoi Tower Project
REM ============================================================================
REM This script compiles and runs the test suite for the Hanoi Tower project
REM on Windows using Visual Studio's command-line tools.
REM
REM Prerequisites:
REM - Visual Studio 2019 or later installed
REM - Engine project already compiled
REM ============================================================================

echo.
echo ╔═══════════════════════════════════════════════════════════╗
echo ║      Hanoi Tower - Build and Run Tests                   ║
echo ╚═══════════════════════════════════════════════════════════╝
echo.

REM Change to the tests directory
cd /d %~dp0

REM Check if we're in the right directory
if not exist "main_test.cpp" (
    echo ERROR: main_test.cpp not found!
    echo Make sure you're running this script from the tests directory.
    pause
    exit /b 1
)

REM Set configuration (Debug or Release)
set CONFIG=Debug
if "%1"=="Release" set CONFIG=Release
if "%1"=="release" set CONFIG=Release

echo Configuration: %CONFIG%
echo.

REM Find Visual Studio installation
set VSWHERE="%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"

if not exist %VSWHERE% (
    echo ERROR: Visual Studio not found!
    echo Please install Visual Studio 2019 or later.
    pause
    exit /b 1
)

REM Get Visual Studio installation path
for /f "usebackq tokens=*" %%i in (`%VSWHERE% -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do (
    set VSINSTALLPATH=%%i
)

if "%VSINSTALLPATH%"=="" (
    echo ERROR: Visual Studio C++ tools not found!
    echo Please install the "Desktop development with C++" workload.
    pause
    exit /b 1
)

REM Set up Visual Studio environment
echo Setting up Visual Studio environment...
call "%VSINSTALLPATH%\VC\Auxiliary\Build\vcvars64.bat" >nul 2>&1

if errorlevel 1 (
    echo ERROR: Failed to set up Visual Studio environment!
    pause
    exit /b 1
)

echo Visual Studio environment ready.
echo.

REM Check if engine.lib exists
if not exist "..\x64\%CONFIG%\engine.lib" (
    echo ERROR: engine.lib not found in ..\x64\%CONFIG%\
    echo Please compile the engine project first.
    pause
    exit /b 1
)

echo Engine library found.
echo.

REM Create build directory if it doesn't exist
if not exist "build" mkdir build

REM Set compiler flags
set INCLUDES=/I..\engine /I..\client /I..\dependencies\glm\include /I..\dependencies\freeglut\include /I..\dependencies\freeimage\include
set CXXFLAGS=/std:c++17 /EHsc /W3 /nologo
set LDFLAGS=/LIBPATH:..\x64\%CONFIG% /LIBPATH:..\dependencies\freeglut\lib\x64\%CONFIG% /LIBPATH:..\dependencies\freeimage\lib\x64\%CONFIG%
set LIBS=engine.lib FreeImage.lib

REM Set debug/release specific flags
if "%CONFIG%"=="Debug" (
    set CXXFLAGS=%CXXFLAGS% /Od /Zi /MDd /D_DEBUG
    set LIBS=%LIBS% freeglut_staticd.lib
    set LDFLAGS=%LDFLAGS% /DEBUG
) else (
    set CXXFLAGS=%CXXFLAGS% /O2 /MD /DNDEBUG
    set LIBS=%LIBS% freeglut_static.lib
)

REM Compile source files
echo Compiling test files...
echo.

cl.exe %CXXFLAGS% %INCLUDES% /c main_test.cpp /Fo:build\main_test.obj
if errorlevel 1 goto :compile_error

cl.exe %CXXFLAGS% %INCLUDES% /c test_utils.cpp /Fo:build\test_utils.obj
if errorlevel 1 goto :compile_error

cl.exe %CXXFLAGS% %INCLUDES% /c test_node.cpp /Fo:build\test_node.obj
if errorlevel 1 goto :compile_error

cl.exe %CXXFLAGS% %INCLUDES% /c test_material.cpp /Fo:build\test_material.obj
if errorlevel 1 goto :compile_error

cl.exe %CXXFLAGS% %INCLUDES% /c test_list.cpp /Fo:build\test_list.obj
if errorlevel 1 goto :compile_error

cl.exe %CXXFLAGS% %INCLUDES% /c test_hanoi.cpp /Fo:build\test_hanoi.obj
if errorlevel 1 goto :compile_error

REM Compile hanoi.cpp from client directory (needed for HanoiGame tests)
cl.exe %CXXFLAGS% %INCLUDES% /c ..\client\hanoi.cpp /Fo:build\hanoi.obj
if errorlevel 1 goto :compile_error

echo.
echo Compilation successful!
echo.

REM Link executable
echo Linking executable...
link.exe /nologo /OUT:run_tests.exe %LDFLAGS% %LIBS% ^
    build\main_test.obj ^
    build\test_utils.obj ^
    build\test_node.obj ^
    build\test_material.obj ^
    build\test_list.obj ^
    build\test_hanoi.obj ^
    build\hanoi.obj

if errorlevel 1 (
    echo.
    echo ERROR: Linking failed!
    pause
    exit /b 1
)

echo Linking successful!
echo.

REM Copy engine.dll to tests directory if needed
if exist "..\x64\%CONFIG%\engine.dll" (
    echo Copying engine.dll...
    copy /Y "..\x64\%CONFIG%\engine.dll" . >nul
)

REM Run tests
echo.
echo ═══════════════════════════════════════════════════════════
echo   Running Tests
echo ═══════════════════════════════════════════════════════════
echo.

run_tests.exe
set TEST_RESULT=%errorlevel%

echo.
echo ═══════════════════════════════════════════════════════════

if %TEST_RESULT%==0 (
    echo   ✓ All tests completed successfully!
) else (
    echo   ✗ Some tests failed. Return code: %TEST_RESULT%
)

echo ═══════════════════════════════════════════════════════════
echo.

pause
exit /b %TEST_RESULT%

:compile_error
echo.
echo ERROR: Compilation failed!
echo Check the error messages above for details.
echo.
pause
exit /b 1

