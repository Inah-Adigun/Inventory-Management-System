#include <stdio.h>
#include "products.h"
#include "inventory.h"
#include "add_products.h"
#include "view_products.h"
#include "search_products.h"
#include "update_quantity.h"
void addProductMenu()
{
    Product newProduct;
    int result;

    printf("\nEnter Product ID: ");
    scanf("%d", &newProduct.id);

    printf("Enter Product Name: ");
    scanf(" %99[^\n]", newProduct.name);

    printf("Enter Product Price: ");
    scanf("%lf", &newProduct.price);

    printf("Enter Product Quantity: ");
    scanf("%d", &newProduct.quantity);

    result = addProduct(newProduct);

    if (result == PRODUCT_ADDED)
        printf("\nProduct added successfully!\n");
    else
        printf("\nFailed to add product. Error code: %d\n", result);
}
void searchProductMenu()
{
    int id;
    int index;

    printf("\nEnter Product ID to search: ");
    scanf("%d", &id);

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
    scanf("%d", &id);

    printf("1. Increase Stock\n");
    printf("2. Decrease Stock\n");
    printf("Choose operation: ");
    scanf("%d", &operation);

    printf("Enter quantity: ");
    scanf("%d", &amount);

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
        printf("\nQuantity updated successfully!\n");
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
        scanf("%d", &choice);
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