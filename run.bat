@echo off
del /Q *.o sfml-app.exe 2>nul

copy /Y "C:\projekt_informatyka_2026_27\smfl_ts\winlibs-x86_64-posix-seh-gcc-14.2.0-mingw-w64ucrt-12.0.0-r2\mingw64\bin\libstdc++-6.dll" . >nul
copy /Y "C:\projekt_informatyka_2026_27\smfl_ts\winlibs-x86_64-posix-seh-gcc-14.2.0-mingw-w64ucrt-12.0.0-r2\mingw64\bin\libgcc_s_seh-1.dll" . >nul
copy /Y "C:\projekt_informatyka_2026_27\smfl_ts\winlibs-x86_64-posix-seh-gcc-14.2.0-mingw-w64ucrt-12.0.0-r2\mingw64\bin\libwinpthread-1.dll" . >nul
copy /Y "C:\projekt_informatyka_2026_27\smfl_ts\SFML-3.1.0-windows-gcc-14.2.0-mingw-64-bit\SFML-3.1.0\bin\sfml-graphics-3.dll" . >nul
copy /Y "C:\projekt_informatyka_2026_27\smfl_ts\SFML-3.1.0-windows-gcc-14.2.0-mingw-64-bit\SFML-3.1.0\bin\sfml-window-3.dll" . >nul
copy /Y "C:\projekt_informatyka_2026_27\smfl_ts\SFML-3.1.0-windows-gcc-14.2.0-mingw-64-bit\SFML-3.1.0\bin\sfml-system-3.dll" . >nul

set PATH=C:\projekt_informatyka_2026_27\smfl_ts\winlibs-x86_64-posix-seh-gcc-14.2.0-mingw-w64ucrt-12.0.0-r2\mingw64\bin;%PATH%
g++ -c main.cpp Game.cpp Menu.cpp -I"C:\projekt_informatyka_2026_27\smfl_ts\SFML-3.1.0-windows-gcc-14.2.0-mingw-64-bit\SFML-3.1.0\include"
g++ main.o Game.o Menu.o -o sfml-app -L"C:\projekt_informatyka_2026_27\smfl_ts\SFML-3.1.0-windows-gcc-14.2.0-mingw-64-bit\SFML-3.1.0\lib" -lsfml-graphics -lsfml-window -lsfml-system