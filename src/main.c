#include <string.h>
#include <stdio.h>
#include "products.h"
#include "inventory.h"
#include "add_products.h"
#include "view_products.h"
#include "search_products.h"
#include "update_quantity.h"
#include "file_handling.h"
int getIntegerInput(void)
{
    int value;
    char line[100];
    char extra;

    while (1)
    {
        if (fgets(line, sizeof(line), stdin) != NULL &&
            sscanf(line, "%d %c", &value, &extra) == 1)
        {
            return value;
        }

        printf("Invalid input. Please enter a whole number: ");
    }
}
double getDoubleInput(void)
{
    double value;
    char line[100];
    char cleaned[100];
    char extra;
    int i, j;
    int digitsInGroup;
    int commaSeen;
    int decimalSeen;
    int valid;

    while (1)
    {
        if (fgets(line, sizeof(line), stdin) != NULL)
        {
            i = 0;
            j = 0;
            digitsInGroup = 0;
            commaSeen = 0;
            decimalSeen = 0;
            valid = 1;

            /* Skip leading spaces */
            while (line[i] == ' ')
                i++;

            for (; line[i] != '\0' && line[i] != '\n'; i++)
            {
                if (line[i] >= '0' && line[i] <= '9')
                {
                    cleaned[j++] = line[i];
                    digitsInGroup++;
                }
                else if (line[i] == ',')
                {
                    if (decimalSeen || digitsInGroup == 0 ||
                        (commaSeen && digitsInGroup != 3) ||
                        (!commaSeen && digitsInGroup > 3))
                    {
                        valid = 0;
                        break;
                    }

                    commaSeen = 1;
                    digitsInGroup = 0;
                }
                else if (line[i] == '.' && !decimalSeen)
                {
                    if (digitsInGroup == 0 ||
                        (commaSeen && digitsInGroup != 3))
                    {
                        valid = 0;
                        break;
                    }
                    decimalSeen = 1;
                    cleaned[j++] = '.';
                    digitsInGroup = 0;
                }
                else if (line[i] == ' ' || line[i] == '\t')
                {
                    while (line[i] == ' ' || line[i] == '\t')
                        i++;

                    if (line[i] != '\n' && line[i] != '\0')
                        valid = 0;

                    break;
                }
                else
                {
                    valid = 0;
                    break;
                }
            }
            cleaned[j] = '\0';
            if (valid && j > 0 && digitsInGroup > 0 &&
                (!commaSeen || decimalSeen || digitsInGroup == 3) &&
                sscanf(cleaned, "%lf %c", &value, &extra) == 1)
            {
                return value;
            }
        }
        printf("Invalid input. Please enter a valid price: ");
    }
}
void addProductMenu()
{
    Product newProduct;
    int result;
    printf("\nEnter Product ID: ");
    newProduct.id = getIntegerInput();
    printf("Enter Product Name: ");
    fgets(newProduct.name, sizeof(newProduct.name), stdin);
    newProduct.name[strcspn(newProduct.name, "\n")] = '\0';
    printf("Enter Product Price: ");
    newProduct.price = getDoubleInput();
    printf("Enter Product Quantity: ");
    newProduct.quantity = getIntegerInput();
    result = addProduct(newProduct);
    if (result == PRODUCT_ADDED)
        {
    saveRecords();
    printf("\nProduct added successfully!\n");
}
    else if (result == INVALID_ID)
{
    printf("\nInvalid Product ID.\n");
}
else if (result == DUPLICATE_ID)
{
    printf("\nDuplicate Product ID. Product already exists.\n");
}
else if (result == EMPTY_NAME)
{
    printf("\nProduct name cannot be empty.\n");
}
else if (result == INVALID_PRICE)
{
    printf("\nInvalid product price.\n");
}
else if (result == INVALID_QUANTITY)
{
    printf("\nInvalid product quantity.\n");
}
else if (result == INVENTORY_FULL)
{
    printf("\nInventory is full.\n");
}
}
void searchProductMenu()
{
    int id;
    int index;
    printf("\nEnter Product ID to search: ");
    id = getIntegerInput();
    index = searchProduct(id);
    if (index == -1)
    {
        printf("\nProduct not found.\n");
    }
    else
    {
        printf("\nProduct Found!\n");
        printf("ID: %d\n", products[index].id);
        printf("Name: %s\n", products[index].name);
        printf("Price: %.2f\n", products[index].price);
        printf("Quantity: %d\n", products[index].quantity);
    }
}
void updateQuantityMenu()
{
    int id, amount, operation;
    int result;
    printf("\nEnter Product ID: ");
    id = getIntegerInput();
    printf("1. Increase Stock\n");
    printf("2. Decrease Stock\n");
    printf("Choose operation: ");
    operation = getIntegerInput();
    printf("Enter quantity: ");
    amount = getIntegerInput();
    if (operation == 1)
        result = updateQuantity(id, amount, INCREASE_STOCK);
    else if (operation == 2)
        result = updateQuantity(id, amount, DECREASE_STOCK);
    else
    {
        printf("\nInvalid operation.\n");
        return;
    }
    if (result == QUANTITY_UPDATED)
        {
    saveRecords();
    printf("\nQuantity updated successfully!\n");
}
    else if (result == PRODUCT_NOT_FOUND)
        printf("\nProduct not found.\n");
    else if (result == INVALID_AMOUNT)
        printf("\nInvalid quantity amount.\n");
    else if (result == INSUFFICIENT_STOCK)
        printf("\nNot enough stock available.\n");
    else
        printf("\nUpdate failed.\n");
}
int main()
{
    loadRecords();
    int choice;
    do
    {
        printf("\n===== INVENTORY MANAGEMENT SYSTEM =====\n");
        printf("1. Add Product\n");
        printf("2. View Products\n");
        printf("3. Search Product\n");
        printf("4. Update Quantity\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        choice = getIntegerInput();
        switch (choice)
        {
            case 1:
                addProductMenu();
                break;
            case 2:
                viewProducts();
                break;
            case 3:
                searchProductMenu();
                break;
            case 4:
                updateQuantityMenu();
                break;
            case 5:
                printf("Exiting Inventory Management System.\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 5);
    return 0;
}