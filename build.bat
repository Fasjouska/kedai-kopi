@echo off
echo Compiling Menengah Coffee (Modular)...
g++ -std=c++17 -Wall -Wextra ^
  main.cpp ^
  utils/utils.cpp ^
  credentials/credentials.cpp ^
  products/products.cpp ^
  ingredients/ingredients.cpp ^
  members/members.cpp ^
  employees/employees.cpp ^
  cashflow/cashflow.cpp ^
  transactions/transactions.cpp ^
  online_orders/online_orders.cpp ^
  -o menengah_coffee.exe

if %errorlevel% neq 0 (
  echo Build GAGAL!
  exit /b %errorlevel%
)

echo Build BERHASIL! Jalankan: .\menengah_coffee.exe
