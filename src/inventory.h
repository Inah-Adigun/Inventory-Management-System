#ifndef INVENTORY_H
#define INVENTORY_H

#include "products.h"

#define Max_Products 50 //Sets limit to 50 products

/*This is the shared inventory we're gonna use for every file 
add - adds products here
search - search through products here
view - view throug here, etc

extern is basically "use the existing inventory, dont create a new one"
*/

extern Product products[Max_Products];
extern int productCount;

#endif