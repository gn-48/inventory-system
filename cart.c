#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cart.h"
#include "commands.h"

/* 找特定ID購物車 */
Cart* find_cart(Store* s , const char* id)
{
    for(Cart* c = s->carts ; c != NULL ; c = c->next)
    {
        if(strcmp(c->id , id) == 0)
            return c;
    }
    return NULL;
}

/* 建立空購物車 */
Cart* add_cart(Store* s , const char* id)
{
    Cart* c = malloc(sizeof(Cart));
    if(c == NULL)
        exit(1);

    strcpy(c->id , id);
    c->items = NULL;
    c->next = s->carts;
    s->carts = c;
    return c;
}

/* 在購物車加品項；同商品數量累加，回傳累加後的總數 */
int add_item(Cart* c , const char* pid , int qty)
{
    /*找到第一個 ID 不小於 pid 的品項 */
    CartItem* prev = NULL;
    CartItem* cur = c->items;
    while(cur != NULL && strcmp(cur->pid , pid) < 0)
    {
        prev = cur;
        cur = cur->next;
    }

    /* 已經有這個商品的話數量累加 */
    if(cur != NULL && strcmp(cur->pid , pid) == 0)
    {
        cur->qty += qty;
        return cur->qty;
    }

    /* 沒有的話建立新品項 插在prev和cur中間 */
    CartItem* node = malloc(sizeof(CartItem));
    if(node == NULL)
        exit(1);
    strcpy(node->pid , pid);
    node->qty = qty;
    node->next = cur;
    if(prev == NULL)
        c->items = node;
    else
        prev->next = node;
    return qty;
}

/* 關閉購物車：從串列中移除 再釋放品項 最後釋放購物車 */
void close_cart(Store* s , Cart* c)
{
    Cart* prev = NULL;
    Cart* cur = s->carts;
    while(cur != NULL && cur != c)
    {
        prev = cur;
        cur = cur->next;
    }
    if(cur == NULL)
        return;

    if(prev == NULL)
        s->carts = c->next;
    else
        prev->next = c->next;

    CartItem* it = c->items;
    while(it != NULL)
    {
        CartItem* next_item = it->next;    /* free 之前先記住下一個 */
        free(it);
        it = next_item;
    }
    free(c);
}


