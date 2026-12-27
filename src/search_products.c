#include <stdio.h>
#include "search_products.h"
#include "inventory.h"
int searchProduct(int id)
{
    int i;
    for (i = 0; i < productCount; i++)
    {
        if (products[i].id == id)
        {
            return i;
        }
    }
    return -1;
}