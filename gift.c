#include <stdio.h>
#include "gift.h"

/* 有價格且有庫存的商品裡  找「售價 − 最舊批次成本」最小的
  平手保留 ID 較小的 */
static Product* pick_gift(Store* s)
{
    Product* best = NULL;
    int best_margin = 0;

    for(Product* p = s->products ; p != NULL ; p = p->next)
    {
        /* 沒價格，或沒有批次 */
        if(p->price == -1 || p->head == NULL)
            continue;

        int margin = p->price - p->head->cost;    /* 可能是負的 */
        if(best == NULL || margin < best_margin)
        {
            best = p;
            best_margin = margin;
        }
    }
    return best;
}

int give_gifts(Store* s , int count)
{
    int given = 0;             /* 實際送出幾個 */
    int gift_cost = 0;         /* 贈品總成本 */

    while(given < count)
    {
        Product* p = pick_gift(s);         /* 每個贈品都要重新挑(因為庫存會改變)  */
        if(p == NULL)
            break;                         /* 沒有商品可挑就不送了 */

        int unit_cost = take_fifo(p , 1);  /* 用 FIFO 拿 1 個  回傳它的成本 */
        printf("GIFT %s @%d\n" , p->id , unit_cost);
        gift_cost += unit_cost;
        given++;
    }

    if(given == 0)
        printf("GIFT none\n");
    if(given < count)
        printf("GIFT_SHORT %d\n" , count - given);

    return gift_cost;
}
