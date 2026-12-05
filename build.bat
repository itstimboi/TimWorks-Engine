
@echo off
setlocal EnableDelayedExpansion
cls

echo gng we compileng this enge
echo.

set SOURCES=

echo [C++] Collecting source files...

for /r "Engine/src" %%F in (*.cpp) do (
    echo [C++] %%F
    set SOURCES=!SOURCES! "%%F"
)

echo.
echo [C] Collecting source files...

for /r "Engine/src" %%F in (*.c) do (
    echo [C] %%F
    set SOURCES=!SOURCES! "%%F"
)

echo.
echo ========================================
echo Compiling TimWorks Engine...
echo ========================================
echo.

g++ -std=c++98 -pedantic-errors -Wall -Wextra -Werror ^
    %SOURCES% ^
    -I"Engine/inc/" ^
    -L"Engine/lib/" ^
    -o "Build/tabuewin.exe" -lTimWorksAPI -lTWOM ^
    -lopengl32 -lkernel32 -luser32 -lgdi32 -static ^
    -static-libgcc -static-libstdc++ ^
    -Wl,-Bstatic -lwinpthread ^
    -Wl,-Bdynamic

echo.
echo.
echo.

if errorlevel 1 (
    echo Build FAILED!
    goto :end
) else (
    echo Build SUCCESS!
)

echo.
echo Launching Tabuewin...

cd /d "%~dp0"
"Build/tabuewin.exe"

:end
echo.
echo.
echo.