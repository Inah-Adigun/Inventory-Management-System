#include <stdio.h>
#include "file_handling.h"
#include "inventory.h"

void saveRecords(void)
{
    FILE *file = fopen("inventory.dat", "wb");

    if (file == NULL)
    {
        printf("Error saving records.\n");
        return;
    }

    fwrite(&productCount, sizeof(int), 1, file);
    fwrite(products, sizeof(Product), productCount, file);

    fclose(file);
}

void loadRecords(void)
{
    FILE *file = fopen("inventory.dat", "rb");

    if (file == NULL)
    {
        return;
    }

    if (fread(&productCount, sizeof(int), 1, file) != 1)
    {
        productCount = 0;
        fclose(file);
        return;
    }

    if (productCount < 0 || productCount > Max_Products)
    {
        productCount = 0;
        fclose(file);
        return;
    }

    if (fread(products, sizeof(Product), productCount, file) != (size_t)productCount)
    {
        productCount = 0;
    }

    fclose(file);
}