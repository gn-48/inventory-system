#include <stdlib.h>
#include "store.h"

/* 移除並free最舊的批次 */
static void remove_first_batch(Product* p)
{
    Batch* b = p->head;
    p->head = b->next;
    if(p->head == NULL)        /* 它是唯一的批次 的話 tail 也要設 NULL */
        p->tail = NULL;
    free(b);
}

/* 從最舊的批次開始取 qty 個並回傳總成本 移除用完的批次*/
int take_fifo(Product* p , int qty)
{
    int cost = 0;

    while(qty > 0 && p->head != NULL)
    {
        Batch* b = p->head;
        int take = (b->qty < qty) ? b->qty : qty;    /* 這批最多能拿多少 */

        cost += take * b->cost;
        b->qty -= take;
        qty -= take;

        if(b->qty == 0)                              /* 這批用完了 */
            remove_first_batch(p);
    }
    return cost;
}
