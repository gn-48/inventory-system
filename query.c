#include <stdio.h>
#include "commands.h"

/* 顯示商品的價格、庫存和每個批次 */
void cmd_query(Store* s , const char* line)
{
    char cmd[32];
    char pid[32];

    /* 拆出商品 ID */
    sscanf(line , "%s %s" , cmd , pid);

    Product* p = find_product(s , pid);
    if(p == NULL)
    {
        printf("ERR NO_PRODUCT\n");
        return;
    }

    /*  算庫存 */
   int stock = product_stock(p);

    /* 第一行：價格 -1 代表還沒設定 印 none */
    printf("QUERY %s %s price=" , p->id , p->name);
    if(p->price == -1)
        printf("none");
    else
        printf("%d" , p->price);
    printf(" stock=%d\n" , stock);

    /* 每個批次一行 最舊的在前 開頭2個空格 */
    for(Batch* b = p->head ; b != NULL ; b = b->next)
        printf("  #%d qty=%d cost=%d\n" , b->id , b->qty , b->cost);
}
