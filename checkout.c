#include <stdio.h>
#include "commands.h"
#include "cart.h"
#include "pricing.h"
#include "gift.h"

/* 檢查：依商品 ID 順序  先看有沒有價格  再看庫存夠不夠。
   全部通過回傳 1   遇到第一個錯誤就印出並回傳 0  */
static int check_cart(Store* s , Cart* c)
{
    for(CartItem* it = c->items ; it != NULL ; it = it->next)
    {
        Product* p = find_product(s , it->pid);

        if(p->price == -1)
        {
            printf("ERR NO_PRICE\n");
            return 0;
        }
        if(product_stock(p) < it->qty)
        {
            printf("ERR INSUFFICIENT %s\n" , it->pid);
            return 0;
        }
    }
    return 1;
}

/* 結帳 */
void cmd_checkout(Store* s , const char* line)
{
    char cmd[32];
    char cid[32];
    int total = 0;             /* 總金額 */
    int cost = 0;              /* 進貨成本 */

    sscanf(line , "%s %s" , cmd , cid);

    Cart* c = find_cart(s , cid);
    if(c == NULL)
    {
        printf("ERR NO_CART\n");
        return;
    }

    /* 檢查沒過 不改庫存與累計 關閉購物車 */
    if(check_cart(s , c) == 0)
    {
        close_cart(s , c);
        return;
    }

printf("RECEIPT %s\n" , c->id);
    for(CartItem* it = c->items ; it != NULL ; it = it->next)
    {
        Product* p = find_product(s , it->pid);
        int percent = promo_percent(s , c , it->pid);                 /* [新增] 這行要打幾折 */
        int subtotal = line_subtotal(p->price , it->qty , percent);   /* [修改] 100 改成 percent */

        if(percent == 100)                                            /* [修改] 沒折扣：原本的格式 */
            printf("  %s x%d @%d = %d\n" , it->pid , it->qty , p->price , subtotal);
        else                                                          /* [新增] 有折扣：多一個 *P% */
            printf("  %s x%d @%d *%d%% = %d\n" , it->pid , it->qty , p->price , percent , subtotal);

        total += subtotal;
        cost += take_fifo(p , it->qty);
    }
    printf("TOTAL %d\n" , total);
    printf("COST %d\n" , cost);

    /* 贈品每滿 1000 元送 1 個 */
    int gift_cost = give_gifts(s , total / 1000);

    /* 累計到整間店的總帳 */
    s->revenue += total;
    s->cogs += cost;
    s->gift_cost += gift_cost;                     /* 贈品成本也要累計 */

    printf("PROFIT %d\n" , total - cost - gift_cost);

    close_cart(s , c);         /* 關閉購物車 */
}
