#include <stdio.h>
#include "cart.h"
#include "commands.h"

/* 建立空購物車 */
void cmd_cart(Store* s , const char* line)
{
    char cmd[32];
    char cid[32];

    sscanf(line , "%s %s" , cmd , cid);

    add_cart(s , cid);         /* 輸入保證不會重複使用開啟中的 ID */
    printf("OK CART %s\n" , cid);
}

/*把商品加入購物車 */
void cmd_add(Store* s , const char* line)
{
    char cmd[32];
    char cid[32];
    char pid[32];
    int qty;

    sscanf(line , "%s %s %s %d" , cmd , cid , pid , &qty);

    /* 先檢查購物車再檢查商品 */
    Cart* c = find_cart(s , cid);
    if(c == NULL)
    {
        printf("ERR NO_CART\n");
        return;
    }

    Product* p = find_product(s , pid);
    if(p == NULL)
    {
        printf("ERR NO_PRODUCT\n");
        return;
    }

    int total = add_item(c , pid , qty);
    printf("OK ADD %s %s %d\n" , cid , pid , total);
}
