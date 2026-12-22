@echo off
REM ===========================================================================
REM  compilar_examenes.bat - compila todos los examenes de EDD (sin ejecutarlos)
REM  Uso:  compilar_examenes.bat
REM ===========================================================================
setlocal enabledelayedexpansion

cd /d "%~dp0"

where g++ >nul 2>nul
if errorlevel 1 (
    echo [ERROR] No se encontro g++ en el PATH.
    echo         Instala MinGW-w64 o agrega la carpeta bin de MinGW al PATH.
    exit /b 1
)

set FLAGS=-std=c++17 -Wall -Wextra -O2 -static

echo.
echo ===========================================================
echo  COMPILANDO examenes (no se ejecutan)
echo ===========================================================

for /r "Examenes" %%F in (*.cpp) do (
    echo.
    echo ---------- %%~nxF ----------
    g++ !FLAGS! "%%F" -o "%%~dpnF.exe"
    if errorlevel 1 (
        echo [FALLO AL COMPILAR] %%~nxF
    ) else (
        echo [OK] %%~dpnF.exe
    )
)

echo.
echo ===========================================================
echo  LISTO. Ejecuta manualmente los examenes interactivos.
echo ===========================================================

endlocal
