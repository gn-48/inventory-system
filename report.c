#include <stdio.h>
#include "commands.h"

/* 列出有庫存的商品與庫存價值 之後印累計營收與損益 */
void cmd_report(Store* s , const char* line)
{
    (void)line;                /* 避免編譯器警告 */

    printf("REPORT\n");

    /* 用id從頭走一遍商品*/
    for(Product* p = s->products ; p != NULL ; p = p->next)
    {
        int stock = 0;        /* 商品的庫存 */
        int value = 0;        /* 商品的庫存價值 */

        for(Batch* b = p->head ; b != NULL ; b = b->next)
        {
            stock += b->qty;
            value += b->qty * b->cost;     /* 每批：數量 × 單位成本 */
        }

        if(stock > 0)                       /* 賣光的商品不列 */
            printf("  %s stock=%d value=%d\n" , p->id , stock , value);
    }

    printf("REVENUE %d\n" , s->revenue);
    printf("COGS %d\n" , s->cogs);
    printf("GIFTCOST %d\n" , s->gift_cost);
    printf("PROFIT %d\n" , s->revenue - s->cogs - s->gift_cost);
}
