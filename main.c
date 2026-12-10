#include <stdio.h>
#include <string.h>
#include "store.h"
#include "cart.h"
#include "commands.h"

int main(void)
{
    Store store;
    char line[256];
    char cmd[32];

    store_init(&store);

    while(fgets(line , sizeof(line) , stdin) != NULL)
    {
        if(sscanf(line , "%31s" , cmd) != 1)
            continue;

        if(strcmp(cmd , "QUIT") == 0)
        {
            break;
        }
        else if(strcmp(cmd , "PRICE") == 0)
        {
            cmd_price(&store , line);
        }
        else if(strcmp(cmd , "IMPORT") == 0)
        {
            cmd_import(&store , line);
        }
        else if(strcmp(cmd , "QUERY") == 0)
        {
            cmd_query(&store , line);
        }
        else if(strcmp(cmd , "REPORT") == 0)
        {
            cmd_report(&store , line);
        }
        else if(strcmp(cmd , "CART") == 0)
        {
            cmd_cart(&store , line);
        }
        else if(strcmp(cmd , "ADD") == 0)
        {
            cmd_add(&store , line);
        }
        else if(strcmp(cmd , "CHECKOUT") == 0)
        {
            cmd_checkout(&store , line);
        }
        else if(strcmp(cmd , "PROMO") == 0)
        {
            cmd_promo(&store , line);
        }
        else if(strcmp(cmd , "SAVE") == 0)
        {
            cmd_save(&store , line);
        }
        else if(strcmp(cmd , "LOAD") == 0)
        {
            cmd_load(&store , line);
        }
    }

    store_free(&store);
    printf("BYE\n");
    return 0;
}
