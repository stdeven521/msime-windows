@echo off
setlocal
if "%~3"=="" exit /b 2
set "BASE=%~f1"
set "TIP=%~f2"
set "BIN=%~f3"
pushd "%~dp0"
if not exist staging mkdir staging
copy /y "%BASE%" staging\MetasequoiaIME_Setup_v0.11.1.exe || exit /b 1
copy /y "%TIP%" staging\MetasequoiaImeTsf.dll || exit /b 1
for %%f in (MetasequoiaImeServer.exe MetasequoiaImeSettings.exe) do (
 copy /y "%BIN%\%%f" staging\%%f || exit /b 1
)
set "PSModulePath=%SystemRoot%\System32\WindowsPowerShell\v1.0\Modules"
powershell.exe -NoProfile -Command "$ErrorActionPreference='Stop'; if((Get-FileHash staging/MetasequoiaIME_Setup_v0.11.1.exe).Hash -ne '321B09FAB2C86C1072AE35E56158D8616698AF2416A8A0FFBED6DAFECB6F2A38'){throw 'Wrong installer'};if((Get-FileHash staging/MetasequoiaImeTsf.dll).Hash -ne (Get-Content dll-sha256.txt -Raw).Trim()){throw 'Wrong DLL'};foreach($f in 'staging/MetasequoiaImeServer.exe','staging/MetasequoiaImeSettings.exe'){(Get-FileHash $f).Hash | Set-Content ($f+'.sha256') -Encoding ascii}" || exit /b 1
rc /nologo /fo staging\Setup.res Setup.rc || exit /b 1
cl /nologo /std:c++17 /W4 /EHsc /O2 /MT /utf-8 Setup.cpp staging\Setup.res /Fo:staging\Setup.obj /Fe:staging\Metasequoia-SpaceEngineers-r8-Full-Setup-unsigned.exe /link /SUBSYSTEM:WINDOWS /DYNAMICBASE /NXCOMPAT user32.lib shell32.lib advapi32.lib ole32.lib
set "RESULT=%ERRORLEVEL%"
popd
exit /b %RESULT%
