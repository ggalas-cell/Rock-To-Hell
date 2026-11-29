SolutionGenerator.exe -bp -make

@echo off
REM Paramètres à modifier au besoin
set targetPath=ide\Mini-Studio
set dllPath=lib\SFML\bin
set filesToCopy=sfml-graphics-d-2.dll sfml-system-d-2.dll sfml-window-d-2.dll sfml-audio-d-2.dll OpenAL32.dll

REM Création des dossiers x64, Debug et Release (si non existants)
echo Creation de %targetPath%...
cd ..
if not exist %targetPath% mkdir %targetPath%

REM Copie des DLLs dans les dossiers Debug et Release
echo Copie des DLLs...
robocopy %dllPath% %targetPath% %filesToCopy% /NJH /NJS /NDL /NFL >NUL
::robocopy "%dllPath%" "%targetPath%\Debug" %filesToCopy% /NJH /NJS /NDL /NFL >NUL
::robocopy "%dllPath%" "%targetPath%\Release" %filesToCopy% /NJH /NJS /NDL /NFL >NUL

echo Operation terminee.
timeout /t 1