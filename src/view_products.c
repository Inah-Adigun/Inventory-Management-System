#include <stdio.h>
#include "view_products.h"
#include "inventory.h"

void viewProducts(void)
{
    int i;

    if (productCount == 0)
    {
        printf("No products recorded.\n");
        return;
    }

    printf("\nID\tName\t\tPrice\t\tQuantity\n");

    for (i = 0; i < productCount; i++)
    {
        printf("%d\t%s\t\t%.2f\t\t%d\n",
               products[i].id,
               products[i].name,
               products[i].price,
               products[i].quantity);
    }
}