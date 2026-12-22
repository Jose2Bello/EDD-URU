@echo off
REM ===========================================================================
REM  compilar_practicas.bat - compila las practicas de EDD (sin ejecutarlas)
REM  Uso:  compilar_practicas.bat
REM  Nota: PracticaEDD.cpp se omite porque conserva errores intencionales
REM        explicados en Tutorial\03_lista_simplemente_enlazada.md
REM ===========================================================================
setlocal enabledelayedexpansion

cd /d "%~dp0"

where g++ >nul 2>nul
if errorlevel 1 (
    echo [ERROR] No se encontro g++ en el PATH.
    echo         Instala MinGW-w64 o agrega la carpeta bin de MinGW al PATH.
    exit /b 1
)

set DIR=Practicas
set FLAGS=-std=c++17 -Wall -Wextra -O2 -static

echo.
echo ===========================================================
echo  COMPILANDO practicas (no se ejecutan)
echo ===========================================================

for %%F in ("%DIR%\*.cpp") do (
    if /i "%%~nF"=="PracticaEDD" (
        echo [OMITIDO] %%~nxF ^(errores explicados en el Tutorial 03^)
    ) else (
        echo.
        echo ---------- %%~nxF ----------
        g++ !FLAGS! "%%F" -o "%DIR%\%%~nF.exe"
        if errorlevel 1 (
            echo [FALLO AL COMPILAR] %%~nxF
        ) else (
            echo [OK] %DIR%\%%~nF.exe
        )
    )
)

echo.
echo ===========================================================
echo  LISTO. Ejecuta manualmente las practicas interactivas.
echo ===========================================================

endlocal
