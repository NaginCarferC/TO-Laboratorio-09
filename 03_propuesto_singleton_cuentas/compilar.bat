@echo off
g++ -std=c++17 -Wall -Wextra -Werror -pedantic Cuenta.cpp RepositorioCliente.cpp GestorRepositorios.cpp main.cpp -o singleton_cuentas.exe
if %errorlevel% neq 0 exit /b %errorlevel%
echo Compilacion exitosa: singleton_cuentas.exe
