@echo off
g++ -std=c++17 -Wall -Wextra -Werror -pedantic main.cpp -o prototype_bullet.exe
if %errorlevel% neq 0 exit /b %errorlevel%
echo Compilacion exitosa: prototype_bullet.exe
