
@echo off
setlocal EnableExtensions EnableDelayedExpansion

:: ============================================================
:: TimWorks Game Builder
:: Builds Tabuewin using TimWorks Engine
:: ============================================================

cd /d "%~dp0"

title TimWorks Game Builder

cls

echo.
echo  ========================================
echo       TimWorks Game Builder
echo  ========================================
echo.

:: ============================================================
:: Configuration
:: ============================================================

set "CC=gcc"
set "CXX=g++"

set "ROOT=%CD%\..\Game"
set "SRC=%ROOT%\src"
set "INC=%ROOT%\include"
set "LIB=%ROOT%\lib"
set "OBJDIR=%ROOT%\obj"
set "BUILD=%CD%\..\Build"

set "BUILDNAME=tabuewin"
set "ENGINE_LIB=TimWorks-Engine-0.0.1-x64"

set "CXX_STANDARD=c++17"

set "CXX_FLAGS=-std=%CXX_STANDARD% -O2 -pedantic-errors -Wall -Wextra -Werror -Wstrict-aliasing"

set "C_FLAGS=-std=c11 -O2 -Wall -Wextra -Werror"

:: ============================================================
:: Clean command
:: ============================================================

if /I "%~1"=="clean" goto :clean

:: ============================================================
:: Verify tools
:: ============================================================

echo [1/6] Checking compiler...

where %CC% >nul 2>&1
if errorlevel 1 (
    echo ERROR: GCC was not found!
    goto :failed
)

where %CXX% >nul 2>&1
if errorlevel 1 (
    echo ERROR: G++ was not found!
    goto :failed
)

echo GCC and G++ found.
echo.

:: ============================================================
:: Verify directories and libraries
:: ============================================================

echo [2/6] Checking project...

if not exist "%SRC%" (
    echo ERROR: Game source directory not found!
    goto :failed
)

if not exist "%INC%" mkdir "%INC%"
if not exist "%LIB%" mkdir "%LIB%"
if not exist "%OBJDIR%" mkdir "%OBJDIR%"
if not exist "%BUILD%" mkdir "%BUILD%"

if not exist "%LIB%\lib%ENGINE_LIB%.a" (
    echo ERROR: TimWorks Engine library not found!
    echo Expected:
    echo %LIB%\lib%ENGINE_LIB%.a
    goto :failed
)

echo Project directories verified.
echo.

:: ============================================================
:: Clean old objects
:: ============================================================

echo [3/6] Preparing build...

if exist "%OBJDIR%" rmdir /S /Q "%OBJDIR%"
mkdir "%OBJDIR%"

set /a CPP_COUNT=0
set /a C_COUNT=0
set /a TOTAL_COUNT=0

set "OBJECTS="

echo Build directory prepared.
echo.

:: ============================================================
:: Compile C++ files
:: ============================================================

echo ========================================
echo          C++ COMPILATION
echo ========================================
echo.

for /R "%SRC%" %%F in (*.cpp) do (

    set /a CPP_COUNT+=1
    set /a TOTAL_COUNT+=1

    set "REL=%%F"
    set "REL=!REL:%SRC%\=!"
    set "OBJNAME=!REL:\=_!"

    for %%A in ("!OBJNAME!") do set "OBJNAME=%%~nA"

    set "OBJNAME=!OBJNAME!.o"

    echo [C++] %%F

    "%CXX%" -c %CXX_FLAGS% ^
        -I"%INC%" ^
        -I"%SRC%" ^
        "%%F" ^
        -o "%OBJDIR%\!OBJNAME!"

    if errorlevel 1 (
        echo.
        echo ERROR: C++ compilation failed!
        echo File: %%F
        goto :failed
    )

    set "OBJECTS=!OBJECTS! "%OBJDIR%\!OBJNAME!""
)

echo.
echo Compiled !CPP_COUNT! C++ files.
echo.

:: ============================================================
:: Compile C files
:: ============================================================

echo ========================================
echo           C COMPILATION
echo ========================================
echo.

for /R "%SRC%" %%F in (*.c) do (

    set /a C_COUNT+=1
    set /a TOTAL_COUNT+=1

    set "REL=%%F"
    set "REL=!REL:%SRC%\=!"
    set "OBJNAME=!REL:\=_!"

    for %%A in ("!OBJNAME!") do set "OBJNAME=%%~nA"

    set "OBJNAME=!OBJNAME!.o"

    echo [C] %%F

    "%CC%" -c %C_FLAGS% ^
        -I"%INC%" ^
        -I"%SRC%" ^
        "%%F" ^
        -o "%OBJDIR%\!OBJNAME!"

    if errorlevel 1 (
        echo.
        echo ERROR: C compilation failed!
        echo File: %%F
        goto :failed
    )

    set "OBJECTS=!OBJECTS! "%OBJDIR%\!OBJNAME!""
)

echo.
echo Compiled !C_COUNT! C files.
echo.

:: ============================================================
:: Verify sources
:: ============================================================

if !TOTAL_COUNT! EQU 0 (
    echo ERROR: No source files found!
    goto :failed
)

:: ============================================================
:: Link executable
:: ============================================================

echo ========================================
echo           LINKING EXECUTABLE
echo ========================================
echo.

"%CXX%" ^
    !OBJECTS! ^
    -L"%LIB%" ^
    -static-libgcc ^
    -static-libstdc++ ^
    -Wl,-Bstatic -lwinpthread ^
    -Wl,-Bdynamic ^
    -l%ENGINE_LIB% ^
    -o "%BUILD%\%BUILDNAME%.exe"

if errorlevel 1 (
    echo.
    echo ERROR: Linking failed!
    goto :failed
)

:: ============================================================
:: Build successful
:: ============================================================

echo.
echo ========================================
echo            BUILD SUCCESSFUL
echo ========================================
echo.

echo Game:       %BUILDNAME%
echo C++ files:  !CPP_COUNT!
echo C files:    !C_COUNT!
echo Total:      !TOTAL_COUNT!
echo.

echo Output:
echo %BUILD%\%BUILDNAME%.exe

echo.
echo ========================================
echo.

exit /b 0

:: ============================================================
:: Clean
:: ============================================================

:clean

echo Cleaning Tabuewin build files...

if exist "%OBJDIR%" rmdir /S /Q "%OBJDIR%"

if exist "%BUILD%\%BUILDNAME%.exe" (
    del /Q "%BUILD%\%BUILDNAME%.exe"
)

echo Clean completed.
exit /b 0

:: ============================================================
:: Failure
:: ============================================================

:failed

echo.
echo ========================================
echo              BUILD FAILED
echo ========================================
echo.

exit /b 1
