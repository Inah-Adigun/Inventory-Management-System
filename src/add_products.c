#include <stdio.h>
#include "add_products.h"
#include "inventory.h"

int addProduct(Product newProduct)
{
    int i;

    // Checks if the product ID inputted is valid (it must be greater than 0 like sas we stated)
    if (newProduct.id <= 0)
    {
        return INVALID_ID;
    }

    // Checks if the product ID already exists when user types it in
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

    // Checks if the price inputted is valid
    if (newProduct.price < 0)
    {
        return INVALID_PRICE;
    }

    // Checks if the quantity inputted is valid
    if (newProduct.quantity < 0)
    {
        return INVALID_QUANTITY;
    }

    // Checks if the inventory is full - (50 Products Max )
    if (productCount >= Max_Products)
    {
        return INVENTORY_FULL;
    }

    // Adds the product to the shared inventory (inventory.c)
    products[productCount] = newProduct;

    // Increase the product count
    productCount++;

    return PRODUCT_ADDED;
}
