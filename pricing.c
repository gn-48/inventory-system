#include <string.h>
#include "pricing.h"

int line_subtotal(int price , int qty , int percent)
{
    return (price * qty * percent + 50) / 100;
}

int promo_percent(Store* s , Cart* c , const char* pid)
{
    if(s->has_promo == 0)
        return 100;                          /* 沒有促銷 */
    if(strcmp(pid , s->promo_b) != 0)
        return 100;                          /* 商品不是 B */

    /* 檢查購物車裡A的 數量夠不夠 N */
    for(CartItem* it = c->items ; it != NULL ; it = it->next)
    {
        if(strcmp(it->pid , s->promo_a) == 0 && it->qty >= s->promo_n)
            return s->promo_p;
    }
    return 100;                              /* 沒有 A 或 A 的數量不夠 */
}
