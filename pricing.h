#ifndef PRICING_H
#define PRICING_H

#include "store.h"

/* 小計 = (價格 × 數量 × 百分比 + 50) / 100 四捨五入 */
int line_subtotal(int price , int qty , int percent);

/* 購物車 c 裡的商品 pid 該用幾P%來算   符合促銷回傳 P，否則回傳 100 */
int promo_percent(Store* s , Cart* c , const char* pid);

#endif
