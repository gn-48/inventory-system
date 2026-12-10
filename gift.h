#ifndef GIFT_H
#define GIFT_H

#include "store.h"

/* 送出 count 個贈品 印出 GIFT 相關行（包含 GIFT none / GIFT_SHORT）回傳贈品總成本 */
int give_gifts(Store* s , int count);

#endif
