@echo off
g++ -std=c++17 -Wall -Wextra -Werror -pedantic Planta.cpp ViveroPrototipos.cpp main.cpp -o prototype_vivero.exe
if %errorlevel% neq 0 exit /b %errorlevel%
echo Compilacion exitosa: prototype_vivero.exe
