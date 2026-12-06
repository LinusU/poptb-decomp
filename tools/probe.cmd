@echo off
setlocal
if "%~1"=="" (
    echo Usage: tools\probe.cmd C:\path\to\MSVC420
    exit /b 2
)
set "MSVC_ROOT=%~f1"
set "MSVC_BIN=%MSVC_ROOT%\bin"
if not exist "%MSVC_BIN%\CL.EXE" (
    echo Missing CL.EXE in the supplied MSVC root.
    exit /b 2
)
if not exist "%MSVC_BIN%\LINK.EXE" (
    echo Missing LINK.EXE in the supplied MSVC root.
    exit /b 2
)
set "PATH=%MSVC_BIN%;%PATH%"
set "INCLUDE=%MSVC_ROOT%\include"
set "LIB=%MSVC_ROOT%\lib"
set "LIBPATH="
set "CL="
set "_CL_="
set "LINK="
set "_LINK_="
set "REPO_ROOT=%~dp0.."
if not exist "%REPO_ROOT%\build\probe" mkdir "%REPO_ROOT%\build\probe"
pushd "%REPO_ROOT%\build\probe" || exit /b 1
"%MSVC_BIN%\CL.EXE" /nologo /c /O2 /MT /Zi /Fdprobe-compile.pdb /Foprobe.obj "%~dp0probe.c"
if errorlevel 1 goto failed
"%MSVC_BIN%\LINK.EXE" /nologo /subsystem:console /incremental:no /debug /pdb:probe.pdb /out:probe.exe probe.obj
if errorlevel 1 goto failed
if not exist probe.pdb goto failed
probe.exe
if errorlevel 1 goto failed
popd
exit /b 0

:failed
popd
exit /b 1
