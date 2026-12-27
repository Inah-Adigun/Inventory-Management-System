#include <stdio.h>
#include "add_products.h"
#include "inventory.h"

int addProduct(Product newProduct)
{
    int i;

    // Checks if the product ID is valid
    if (newProduct.id <= 0)
    {
        return INVALID_ID;
    }

    // Checks if the product ID already exists
    for (i = 0; i < productCount; i++)
    {
        if (products[i].id == newProduct.id)
        {
            return DUPLICATE_ID;
        }
    }

    // Checks if the product name is empty
    if (newProduct.name[0] == '\0')
    {
        return EMPTY_NAME;
    }

    // Checks if the price is valid
    if (newProduct.price < 0)
    {
        return INVALID_PRICE;
    }

    // Checks if the quantity is valid
    if (newProduct.quantity < 0)
    {
        return INVALID_QUANTITY;
    }

    // Checks if the inventory is full
    if (productCount >= Max_Products)
    {
        return INVENTORY_FULL;
    }

    // Add the product to the inventory
    products[productCount] = newProduct;

    // Increase the product count
    productCount++;

    return PRODUCT_ADDED;
}
