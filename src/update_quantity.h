#ifndef UPDATE_QUANTITY_H
#define UPDATE_QUANTITY_H

enum QuantityOperation
{
    INCREASE_STOCK,
    DECREASE_STOCK
};

enum UpdateQuantityResult
{
    QUANTITY_UPDATED,
    PRODUCT_NOT_FOUND,
    INVALID_AMOUNT,
    INVALID_OPERATION,
    INSUFFICIENT_STOCK
};

int updateQuantity(int id, int amount, int operation);

#endif