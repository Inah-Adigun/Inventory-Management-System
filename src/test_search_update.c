#include <stdio.h>
#include "products.h"
#include "inventory.h"
#include "search_products.h"
#include "update_quantity.h"

int main()
{
    Product p = {101, "Rice", 2500.00, 20};

    products[0] = p;
    productCount = 1;

    printf("Testing Search Product:\n");

    if (searchProduct(101) == 0)
        printf("PASS: Product found.\n");
    else
        printf("FAIL: Product not found.\n");

    if (searchProduct(999) == -1)
        printf("PASS: Missing product handled.\n");
    else
        printf("FAIL: Missing product check failed.\n");

    printf("\nTesting Update Quantity:\n");

    if (updateQuantity(101, 5, INCREASE_STOCK) == QUANTITY_UPDATED)
        printf("PASS: Stock increased.\n");
    else
        printf("FAIL: Stock increase failed.\n");

    if (products[0].quantity == 25)
        printf("PASS: New quantity is 25.\n");
    else
        printf("FAIL: Incorrect quantity.\n");

    if (updateQuantity(101, 3, DECREASE_STOCK) == QUANTITY_UPDATED)
        printf("PASS: Stock decreased.\n");
    else
        printf("FAIL: Stock decrease failed.\n");

    if (products[0].quantity == 22)
        printf("PASS: New quantity is 22.\n");
    else
        printf("FAIL: Incorrect quantity.\n");

    if (updateQuantity(101, 30, DECREASE_STOCK) == INSUFFICIENT_STOCK)
        printf("PASS: Insufficient stock handled.\n");
    else
        printf("FAIL: Insufficient stock check failed.\n");

    if (updateQuantity(999, 2, INCREASE_STOCK) == PRODUCT_NOT_FOUND)
        printf("PASS: Missing product handled during update.\n");
    else
        printf("FAIL: Missing product check failed.\n");

    return 0;
}