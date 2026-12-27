#include "update_quantity.h"
#include "search_products.h"
#include "inventory.h"

int updateQuantity(int id, int amount, int operation)
{
    int index;

    if (amount <= 0)
    {
        return INVALID_AMOUNT;
    }

    if (operation != INCREASE_STOCK && operation != DECREASE_STOCK)
    {
        return INVALID_OPERATION;
    }

    index = searchProduct(id);

    if (index == -1)
    {
        return PRODUCT_NOT_FOUND;
    }

    if (operation == DECREASE_STOCK)
    {
        if (amount > products[index].quantity)
        {
            return INSUFFICIENT_STOCK;
        }

        products[index].quantity -= amount;
    }
    else
    {
        products[index].quantity += amount;
    }

    return QUANTITY_UPDATED;
}