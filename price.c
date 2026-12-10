#include <stdio.h>
#include "commands.h"

void cmd_price(Store* s , const char* line)
{
    char cmd[32];
    char pid[32];
    int price;

    sscanf(line , "%s %s %d" , cmd , pid , &price);

    Product* p = find_product(s , pid);
    if(p == NULL)
    {
        printf("ERR NO_PRODUCT\n");
    }
    else
    {
        p->price = price;
        printf("OK PRICE %s %d\n" , p->id , p->price);
    }
}
