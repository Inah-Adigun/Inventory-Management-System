#ifndef PRODUCT_H
#define PRODUCT_H

typedef struct
{
    int id;
    char name[100]; //Space for products names...100 characters.
    double price;
    int quantity;
} Product;

#endif