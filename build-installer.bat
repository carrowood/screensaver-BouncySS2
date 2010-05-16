del /f Release\BouncySS.zip
"C:\Program Files\7-Zip\7z.EXE" a Release\BouncySS.zip *.h *.cpp *.sln *.vcproj *.ico *.txt *.nsi *.rc *.bat
"C:\Program Files (x86)\NSIS\makensis.exe" install.nsi

pause