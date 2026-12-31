@echo off
gcc src/graphical_main.c src/inventory.c src/add_products.c src/view_products.c src/search_products.c src/update_quantity.c src/file_handling.c -o InventorySystem.exe -mwindows -luser32 -lgdi32

if %errorlevel% equ 0 (
    echo Build successful!
) else (
    echo Build failed!
)

pause

REM run .\build.bat in the terminal instead of the whole compiler command