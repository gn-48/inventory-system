#ifndef CART_H
#define CART_H

#include "store.h"

/* 購物車基本操作 */
Cart* find_cart(Store* s , const char* id);                 /* 找購物車 */
Cart* add_cart(Store* s , const char* id);                  /* 建立空購物車 */
int add_item(Cart* c , const char* pid , int qty);          /* 加品項，回傳累加後的總數量 */
void close_cart(Store* s , Cart* c);                        /* 關閉購物車並釋放記憶體 */

#endif
