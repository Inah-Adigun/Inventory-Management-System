# Inventory Management System

A simple management system designed to help users record, track, and manage available products and stock levels efficiently.

## About the Project

The Inventory Management System is a console-based application developed using the C programming language. It is designed to help small business owners manage product records and monitor available stock.

The system provides basic inventory operations, allowing users to add products, view recorded products, search for specific products, and update stock quantities.

## Project Objectives

- Add new products.
- View all recorded products.
- Search for specific products using their IDs.
- Increase or decrease product quantities.
- Save product records for future use.

## Features

- **Add Product:** Records a new product with its ID, name, price, and quantity.
- **View Products:** Displays all products in the inventory.
- **Search Product:** Finds a product using its unique ID.
- **Update Quantity:** Allows users to increase or decrease available stock.
- **Input Validation:** Prevents invalid entries, duplicate product IDs, and insufficient stock deductions.
- **File Handling:** Saves product records so they remain available when the program is reopened.

## Technologies Used

- C Programming Language
- Visual Studio Code
- GCC Compiler
- Git and GitHub

## Development Approach

The project follows the Software Development Life Cycle (SDLC), with emphasis on top-down design and modular programming.

The system is divided into smaller modules, with each module responsible for a specific operation.

<<<<<<< HEAD
## Prototype 
View the prototype design phase of our inventory system "[https://www.figma.com/design/5ENJwrkKmWZRNN6INpitCE/Inventory-System-preview?node-id=0-1&t=HpoRRnP4BH2RTIad-1]
=======
## Screenshots

Screenshots demonstrating the application's features and operations can be found in the [`screenshots`](screenshots/) folder.

## Prototype

View the graphical design preview of the Inventory Management System:

[View Inventory System Prototype on Figma](https://www.figma.com/design/5ENJwrkKmWZRNN6INpitCE/Inventory-System-preview?node-id=0-1&t=HpoRRnP4BH2RTIad-1)
## How to Run

### Requirements
- GCC compiler
- Visual Studio Code (recommended)

### Steps

1. Clone or download this repository.
2. Extract the project folder if downloaded as a ZIP.
3. Open the `Inventory-Management-System` folder in Visual Studio Code.
4. Open the terminal in the main project folder (not inside `src`).
5. Compile the program using:

```bash
gcc src/main.c src/inventory.c src/add_products.c src/view_products.c src/search_products.c src/update_quantity.c src/file_handling.c -o inventory.exe
```

6. Run the application.

For Windows PowerShell:

```powershell
.\inventory.exe
```

For Linux/macOS:

```bash
./inventory.exe
```
## How to Test

After running the application, use the menu to test the following features:

1. **Add Product:** Enter a product's ID, name, price and quantity.
2. **View Products:** Display all recorded products.
3. **Search Product:** Search for a product using its ID.
4. **Update Quantity:** Increase or decrease a product's stock.
5. **Input Validation:** Try invalid entries, such as letters instead of numbers, negative values and duplicate product IDs.
6. **File Handling:** Exit and reopen the application to confirm that previously recorded products are still available.

The application should display appropriate messages when operations succeed or invalid entries are detected.
## Project Status

The console-based application has been implemented and tested. Its main functions, input validation, and file handling are working.

Further documentation and presentation preparation are ongoing.
>>>>>>> 055d1dd85595bbcacd868ba98930e7c1c670fe65

## Institution

Fountain University, Osogbo.