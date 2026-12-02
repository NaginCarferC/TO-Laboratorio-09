@echo off
g++ -std=c++17 -Wall -Wextra -Werror -pedantic FooManager.cpp main.cpp -o singleton_foomanager.exe
if %errorlevel% neq 0 exit /b %errorlevel%
echo Compilacion exitosa: singleton_foomanager.exe
