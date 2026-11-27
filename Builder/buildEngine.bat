
@echo off
setlocal EnableExtensions EnableDelayedExpansion

cd /d "%~dp0"

title TimWorks Unified Build System
cls

echo.
echo ========================================
echo       TimWorks Unified Build System
echo ========================================
echo.

:: ================================================================
:: CONFIGURATION
:: ================================================================

set "CC=gcc"
set "CXX=g++"
set "AR=ar"

set "ROOT=%CD%"

:: TimWorks API
set "API=%ROOT%\..\..\TWAPI"
set "API_SRC=%API%\src"
set "API_INCLUDE=%API%\include"
set "API_THIRD_PARTY=%API%\third-party-includes"
set "API_BUILD=%API%\build"
set "API_LIB=%API%\lib"

:: TimWorks Engine
set "ENGINE=%ROOT%\..\Engine"
set "INCLUDE=%ROOT%\..\include"
set "LIB=%ROOT%\..\lib"

set "BUILD=%ROOT%\..\Build"
set "OBJDIR=%ROOT%\obj"

:: Game
set "GAME=%ROOT%\..\Game"
set "GAME_INCLUDE=%GAME%\include"
set "GAME_LIB=%GAME%\lib"

:: Output names
set "API_LIBRARY=libTimWorksAPI.a"
set "DLL_NAME=TimWorks-Engine-0.0.1-x64"
set "DLL_FILE=%BUILD%\%DLL_NAME%.dll"
set "IMPORT_LIB=%GAME_LIB%\libTimWorks-Engine-0.0.1-x64.a"

:: Compiler flags
set "CXX_FLAGS=-std=c++17 -O2 -pedantic-errors -Wall -Wextra -Werror -Wstrict-aliasing -fno-elide-constructors"

set "C_FLAGS=-std=c89 -O2 -pedantic-errors -Wall -Wextra -Werror -Wstrict-aliasing"

set /a API_COUNT=0
set /a CPP_COUNT=0
set /a C_COUNT=0
set /a TOTAL_COUNT=0

:: ================================================================
:: CHECK COMPILERS
:: ================================================================

echo [1/7] Checking build tools...
echo.

where %CC% >nul 2>&1
if errorlevel 1 (
    echo ERROR: GCC not found!
    goto :failed
)

where %CXX% >nul 2>&1
if errorlevel 1 (
    echo ERROR: G++ not found!
    goto :failed
)

where %AR% >nul 2>&1
if errorlevel 1 (
    echo ERROR: GNU AR not found!
    goto :failed
)

echo GCC found.
echo G++ found.
echo GNU AR found.
echo.

:: ================================================================
:: CHECK PROJECT DIRECTORIES
:: ================================================================

echo [2/7] Checking project directories...
echo.

if not exist "%API_SRC%" (
    echo ERROR: TimWorks API source directory missing!
    echo %API_SRC%
    goto :failed
)

if not exist "%API_INCLUDE%" (
    echo ERROR: TimWorks API include directory missing!
    echo %API_INCLUDE%
    goto :failed
)

if not exist "%ENGINE%" (
    echo ERROR: Engine directory missing!
    goto :failed
)

if not exist "%INCLUDE%" (
    echo ERROR: Engine include directory missing!
    goto :failed
)

if not exist "%BUILD%" mkdir "%BUILD%"
if not exist "%API_BUILD%" mkdir "%API_BUILD%"
if not exist "%API_LIB%" mkdir "%API_LIB%"
if not exist "%OBJDIR%" mkdir "%OBJDIR%"
if not exist "%GAME_INCLUDE%" mkdir "%GAME_INCLUDE%"
if not exist "%GAME_LIB%" mkdir "%GAME_LIB%"

echo Project directories verified.
echo.

:: ================================================================
:: BUILD TIMWORKS API
:: ================================================================

echo ========================================
echo          [1/3] BUILDING TWAPI
echo ========================================
echo.

echo Preparing API build...

if exist "%API_BUILD%" rmdir /S /Q "%API_BUILD%"
mkdir "%API_BUILD%"

echo.

:: ------------------------------------------------
:: TWAPI.c
:: ------------------------------------------------

echo [API] TWAPI.c

"%CC%" -std=c89 -O3 -Wall -Wextra -pedantic -Werror ^
    -Wstrict-prototypes -Wmissing-prototypes ^
    -Wold-style-definition -Wstrict-aliasing ^
    -D_FORTIFY_SOURCE=2 ^
    -I"%API_SRC%" ^
    -I"%API_INCLUDE%" ^
    -I"%API_THIRD_PARTY%" ^
    -c "%API_SRC%\TWAPI.c" ^
    -o "%API_BUILD%\TWAPI.o"

if errorlevel 1 goto :api_failed

set /a API_COUNT+=1

:: ------------------------------------------------
:: TW_audio.c
:: ------------------------------------------------

echo [API] TW_audio.c

"%CC%" -std=c89 -O3 -Wall -Wextra -pedantic ^
    -Wno-stringop-overflow ^
    -Wstrict-prototypes -Wold-style-definition ^
    -Wno-error=stringop-overflow ^
    -I"%API_SRC%" ^
    -I"%API_INCLUDE%" ^
    -I"%API_THIRD_PARTY%" ^
    -c "%API_SRC%\TW_audio.c" ^
    -o "%API_BUILD%\TW_audio.o"

if errorlevel 1 goto :api_failed

set /a API_COUNT+=1

:: ------------------------------------------------
:: TW_framebuffer.c
:: ------------------------------------------------

echo [API] TW_framebuffer.c

"%CC%" -std=c89 -O3 -Wall -Wextra -pedantic -Werror ^
    -Wstrict-prototypes -Wmissing-prototypes ^
    -Wold-style-definition -Wstrict-aliasing ^
    -D_FORTIFY_SOURCE=2 ^
    -I"%API_SRC%" ^
    -I"%API_INCLUDE%" ^
    -I"%API_THIRD_PARTY%" ^
    -c "%API_SRC%\TW_framebuffer.c" ^
    -o "%API_BUILD%\TW_framebuffer.o"

if errorlevel 1 goto :api_failed

set /a API_COUNT+=1

:: ------------------------------------------------
:: TW_platform.c
:: ------------------------------------------------

echo [API] TW_platform.c

"%CC%" -std=c89 -O3 -Wall -Wextra -pedantic -Werror ^
    -Wstrict-prototypes -Wmissing-prototypes ^
    -Wold-style-definition -Wstrict-aliasing ^
    -D_FORTIFY_SOURCE=2 ^
    -I"%API_SRC%" ^
    -I"%API_INCLUDE%" ^
    -I"%API_THIRD_PARTY%" ^
    -c "%API_SRC%\TW_platform.c" ^
    -o "%API_BUILD%\TW_platform.o"

if errorlevel 1 goto :api_failed

set /a API_COUNT+=1

:: ------------------------------------------------
:: TW_window.c
:: ------------------------------------------------

echo [API] TW_window.c

"%CC%" -std=c89 -O3 -Wall -Wextra -pedantic -Werror ^
    -Wstrict-prototypes -Wmissing-prototypes ^
    -Wold-style-definition -Wstrict-aliasing ^
    -D_FORTIFY_SOURCE=2 ^
    -I"%API_SRC%" ^
    -I"%API_INCLUDE%" ^
    -I"%API_THIRD_PARTY%" ^
    -c "%API_SRC%\TW_window.c" ^
    -o "%API_BUILD%\TW_window.o"

if errorlevel 1 goto :api_failed

set /a API_COUNT+=1

:: ------------------------------------------------
:: TW_win32.c
:: ------------------------------------------------

echo [API] TW_win32.c

"%CC%" -std=c89 -O3 -Wall -Wextra -pedantic -Werror ^
    -Wstrict-prototypes -Wmissing-prototypes ^
    -Wold-style-definition -Wstrict-aliasing ^
    -D_FORTIFY_SOURCE=2 ^
    -I"%API_SRC%" ^
    -I"%API_INCLUDE%" ^
    -I"%API_THIRD_PARTY%" ^
    -c "%API_SRC%\TW_win32.c" ^
    -o "%API_BUILD%\TW_win32.o" ^
    -Wno-long-long

if errorlevel 1 goto :api_failed

set /a API_COUNT+=1

:: ------------------------------------------------
:: TW_mutex.c
:: ------------------------------------------------

echo [API] TW_mutex.c

"%CC%" -std=c89 -O3 -Wall -Wextra -pedantic -Werror ^
    -Wstrict-prototypes -Wmissing-prototypes ^
    -Wold-style-definition -Wstrict-aliasing ^
    -D_FORTIFY_SOURCE=2 ^
    -I"%API_SRC%" ^
    -I"%API_INCLUDE%" ^
    -I"%API_THIRD_PARTY%" ^
    -c "%API_SRC%\TW_mutex.c" ^
    -o "%API_BUILD%\TW_mutex.o"

if errorlevel 1 goto :api_failed

set /a API_COUNT+=1

:: ------------------------------------------------
:: TW_mutex_win32.c
:: ------------------------------------------------

echo [API] TW_mutex_win32.c

"%CC%" -std=c89 -O3 -Wall -Wextra -pedantic -Werror ^
    -Wstrict-prototypes -Wmissing-prototypes ^
    -Wold-style-definition -Wstrict-aliasing ^
    -D_FORTIFY_SOURCE=2 ^
    -I"%API_SRC%" ^
    -I"%API_INCLUDE%" ^
    -I"%API_THIRD_PARTY%" ^
    -c "%API_SRC%\TW_mutex_win32.c" ^
    -o "%API_BUILD%\TW_mutex_win32.o"

if errorlevel 1 goto :api_failed

set /a API_COUNT+=1

echo.
echo Successfully compiled !API_COUNT! API files.
echo.

:: ================================================================
:: CREATE API STATIC LIBRARY
:: ================================================================

echo Creating TimWorks API static library...
echo.

"%AR%" rcs "%API_LIB%\%API_LIBRARY%" ^
    "%API_BUILD%\TWAPI.o" ^
    "%API_BUILD%\TW_audio.o" ^
    "%API_BUILD%\TW_framebuffer.o" ^
    "%API_BUILD%\TW_platform.o" ^
    "%API_BUILD%\TW_window.o" ^
    "%API_BUILD%\TW_win32.o" ^
    "%API_BUILD%\TW_mutex.o" ^
    "%API_BUILD%\TW_mutex_win32.o"

if errorlevel 1 goto :api_failed

echo.
echo Verifying API archive...
echo.

"%AR%" t "%API_LIB%\%API_LIBRARY%"

if errorlevel 1 goto :api_failed

:: ================================================================
:: DEPLOY API
:: ================================================================

echo.
echo Deploying TimWorks API...
echo.

copy /Y "%API_LIB%\%API_LIBRARY%" "%LIB%\%API_LIBRARY%" >nul

if errorlevel 1 goto :deploy_failed

echo Static library copied to:
echo   %LIB%
echo.

echo Copying API public headers...

xcopy "%API_INCLUDE%\*" "%GAME_INCLUDE%\" /E /I /Y >nul

if errorlevel 1 goto :deploy_failed

echo API headers copied to:
echo   %GAME_INCLUDE%
echo.

:: ================================================================
:: BUILD TIMWORKS ENGINE
:: ================================================================

echo ========================================
echo        [2/3] BUILDING ENGINE
echo ========================================
echo.

if exist "%OBJDIR%" rmdir /S /Q "%OBJDIR%"
mkdir "%OBJDIR%"

if exist "%OBJDIR%\objects.rsp" del /Q "%OBJDIR%\objects.rsp"

echo Compiling C++ files...
echo.

for /R "%ENGINE%" %%F in (*.cpp) do (
    set /a CPP_COUNT+=1
    set /a TOTAL_COUNT+=1

    set "OBJNAME=cpp_!CPP_COUNT!.o"

    echo [C++] %%F

    "%CXX%" -c %CXX_FLAGS% ^
        -DTWE_BUILD_DLL ^
        -I"%INCLUDE%" ^
        -I"%ENGINE%" ^
        -I"%API_INCLUDE%" ^
        -I"%API_THIRD_PARTY%" ^
        "%%F" ^
        -o "%OBJDIR%\!OBJNAME!"

    if errorlevel 1 (
        echo.
        echo ERROR: C++ compilation failed!
        echo %%F
        goto :compile_failed
    )

    echo "%OBJDIR%\!OBJNAME!" >> "%OBJDIR%\objects.rsp"
)

echo.
echo Successfully compiled !CPP_COUNT! C++ files.
echo.

:: ------------------------------------------------
:: Compile C
:: ------------------------------------------------

echo Compiling C files...
echo.

for /R "%ENGINE%" %%F in (*.c) do (
    set /a C_COUNT+=1
    set /a TOTAL_COUNT+=1

    set "OBJNAME=c_!C_COUNT!.o"

    echo [C] %%F

    "%CC%" -c %C_FLAGS% ^
        -DTWE_BUILD_DLL ^
        -I"%INCLUDE%" ^
        -I"%ENGINE%" ^
        -I"%API_INCLUDE%" ^
        -I"%API_THIRD_PARTY%" ^
        "%%F" ^
        -o "%OBJDIR%\!OBJNAME!"

    if errorlevel 1 (
        echo.
        echo ERROR: C compilation failed!
        echo %%F
        goto :compile_failed
    )

    echo "%OBJDIR%\!OBJNAME!" >> "%OBJDIR%\objects.rsp"
)
echo.
echo Successfully compiled !C_COUNT! C files.
echo.

if !TOTAL_COUNT! EQU 0 (
    echo ERROR: No Engine source files found!
    goto :compile_failed
)

:: ================================================================
:: LINK ENGINE DLL
:: ================================================================

echo ========================================
echo          [3/3] LINKING ENGINE
echo ========================================
echo.

"%CXX%" -shared ^
    @"%OBJDIR%\objects.rsp" ^
    -L"%LIB%" ^
    -lTimWorksAPI ^
    -lgdi32 ^
    -lopengl32 ^
    -luser32 ^
    -lkernel32 ^
    -lversion ^
    -static-libstdc++ ^
    -static-libgcc ^
    -Wl,--exclude-all-symbols ^
    -Wl,--out-implib,"%IMPORT_LIB%" ^
    -o "%DLL_FILE%"

if errorlevel 1 goto :link_failed

:: ================================================================
:: SUCCESS
:: ================================================================

echo.
echo ========================================
echo          BUILD SUCCESSFUL
echo ========================================
echo.

echo TimWorks API:
echo   Compiled files: !API_COUNT!
echo   Library: %LIB%\%API_LIBRARY%

echo.
echo TimWorks Engine:
echo   C++ files: !CPP_COUNT!
echo   C files:   !C_COUNT!
echo   Total:     !TOTAL_COUNT!

echo.
echo Engine DLL:
echo   %DLL_FILE%

echo.
echo Import library:
echo   %IMPORT_LIB%

echo.
echo Game headers:
echo   %GAME_INCLUDE%

echo.
echo ========================================
echo.

exit /b 0

:: ================================================================
:: ERROR HANDLERS
:: ================================================================

:api_failed

echo.
echo ========================================
echo       TIMWORKS API BUILD FAILED
echo ========================================
echo.
exit /b 1

:deploy_failed

echo.
echo ========================================
echo       API DEPLOYMENT FAILED
echo ========================================
echo.
exit /b 1

:compile_failed

echo.
echo ========================================
echo       ENGINE COMPILATION FAILED
echo ========================================
echo.
exit /b 1

:link_failed

echo.
echo ========================================
echo       ENGINE LINKING FAILED
echo ========================================
echo.
exit /b 1

:failed

echo.
echo ========================================
echo          BUILD SYSTEM FAILED
echo ========================================
echo.
exit /b 1
