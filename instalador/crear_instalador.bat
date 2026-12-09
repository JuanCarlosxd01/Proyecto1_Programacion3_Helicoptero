@echo off
setlocal
chcp 65001 >nul

set QTBIN=C:\Qt\6.12.0\mingw_64\bin
set MINGWBIN=C:\Qt\Tools\mingw1310_64\bin
set PATH=%QTBIN%;%MINGWBIN%;%PATH%

set INSTALADOR=%~dp0
set PROYECTO=%~dp0..
set COMPILACION=%PROYECTO%\build\Release
set DEPLOY=%INSTALADOR%deploy

if not exist "%QTBIN%\qmake.exe" (
    echo No se encontro Qt en %QTBIN%
    goto error
)

echo.
echo [1/4] Compilando en modo Release...
if exist "%COMPILACION%" rmdir /s /q "%COMPILACION%"
mkdir "%COMPILACION%"
pushd "%COMPILACION%"
qmake "%PROYECTO%\Proyecto1_Programacion3_Helicoptero.pro" -spec win32-g++ "CONFIG+=release" "CONFIG-=debug_and_release" "CONFIG-=debug"
if errorlevel 1 ( popd & goto error )
mingw32-make -j4
if errorlevel 1 ( popd & goto error )
popd

set EXE=%COMPILACION%\HelicopterRescue.exe
if not exist "%EXE%" set EXE=%COMPILACION%\release\HelicopterRescue.exe
if not exist "%EXE%" (
    echo No se encontro HelicopterRescue.exe despues de compilar
    goto error
)

echo.
echo [2/4] Copiando el juego y las DLL de Qt...
if exist "%DEPLOY%" rmdir /s /q "%DEPLOY%"
mkdir "%DEPLOY%"
copy /y "%EXE%" "%DEPLOY%\" >nul
windeployqt --release --no-translations --compiler-runtime "%DEPLOY%\HelicopterRescue.exe"
if errorlevel 1 goto error

echo.
echo [3/4] Copiando librerias de MinGW...
copy /y "%MINGWBIN%\libgcc_s_seh-1.dll" "%DEPLOY%\" >nul
copy /y "%MINGWBIN%\libstdc++-6.dll" "%DEPLOY%\" >nul
copy /y "%MINGWBIN%\libwinpthread-1.dll" "%DEPLOY%\" >nul

echo.
echo [4/4] Creando el instalador con Inno Setup...
set ISCC=
if exist "%ProgramFiles(x86)%\Inno Setup 6\ISCC.exe" set ISCC=%ProgramFiles(x86)%\Inno Setup 6\ISCC.exe
if exist "%ProgramFiles%\Inno Setup 6\ISCC.exe" set ISCC=%ProgramFiles%\Inno Setup 6\ISCC.exe
if exist "%LOCALAPPDATA%\Programs\Inno Setup 6\ISCC.exe" set ISCC=%LOCALAPPDATA%\Programs\Inno Setup 6\ISCC.exe
if exist "%ProgramFiles(x86)%\Inno Setup 7\ISCC.exe" set ISCC=%ProgramFiles(x86)%\Inno Setup 7\ISCC.exe
if exist "%ProgramFiles%\Inno Setup 7\ISCC.exe" set ISCC=%ProgramFiles%\Inno Setup 7\ISCC.exe
if exist "%LOCALAPPDATA%\Programs\Inno Setup 7\ISCC.exe" set ISCC=%LOCALAPPDATA%\Programs\Inno Setup 7\ISCC.exe

if "%ISCC%"=="" (
    echo.
    echo La carpeta deploy ya esta lista, pero no se encontro Inno Setup.
    echo Instalalo desde https://jrsoftware.org/isdl.php y vuelve a correr este archivo,
    echo o abre HelicopterRescue.iss con Inno Setup y presiona Compile.
    goto fin
)

"%ISCC%" "%INSTALADOR%HelicopterRescue.iss"
if errorlevel 1 goto error

echo.
echo Listo. El instalador esta en:
echo %INSTALADOR%salida\Setup_HelicopterRescue.exe
explorer "%INSTALADOR%salida"
goto fin

:error
echo.
echo Ocurrio un error. Revisa los mensajes de arriba.

:fin
echo.
pause
