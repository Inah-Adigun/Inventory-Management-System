#include <stdio.h>
#include "products.h"

#ifndef ADD_PRODUCT_H
#define ADD_PRODUCT_H

enum AddProductResult
{
    PRODUCT_ADDED,
    INVALID_ID,
    DUPLICATE_ID,
    EMPTY_NAME,
    INVALID_PRICE,
    INVALID_QUANTITY,
    INVENTORY_FULL
};

int addProduct(Product newProduct);

#endif