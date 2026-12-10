#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"
#include "cart.h"

void store_init(Store* s) //初始化整個商店
{
     s->products = NULL;
     s->next_batch_id = 1;     //批次編號從1開始
     s->revenue = 0;
     s->cogs = 0;
     s->gift_cost = 0;
     s->carts = NULL;
     s->has_promo = 0;          /* 一開始沒有促銷 */
     s->promo_a[0] = '\0';
     s->promo_n = 0;
     s->promo_b[0] = '\0';
     s->promo_p = 0;
}

Product* find_product(Store* s , const char* id) //用id找商品的指標
{
    for(Product* cur = s->products ; cur != NULL ; cur = cur->next)
    {
        if(strcmp(cur->id , id) == 0)
            return cur;
    }
    return NULL;
}

Product* add_product(Store* s , const char* id , const char* name) //把商品插入節點(按照編號由小到大)
{
    Product* node = malloc(sizeof(Product));
    if(node == NULL)
        exit(1);
    strcpy(node->id , id);
    strcpy(node->name , name);
    node->head = NULL;
    node->tail = NULL;
    node->price = -1;
    node->next = NULL;

    Product* prev = NULL;
    Product* cur = s->products;
    while(cur != NULL && strcmp(cur->id , id) < 0)
    {
        prev = cur;
        cur = cur->next;
    }

    node->next = cur;
    if(prev == NULL)
        s->products = node;
    else
        prev->next = node;

    return node;
}

//加入批次到各個商品
/* 在商品 p 的批次   串列尾端接一個批次   編號由呼叫的人指定（LOAD 要保留存檔的編號） */
void append_batch(Product* p , int id , int qty , int cost)
{
    Batch* b = malloc(sizeof(Batch));
    if(b == NULL)
        exit(1);

    b->id = id;
    b->qty = qty;
    b->cost = cost;
    b->next = NULL;

    if(p->tail == NULL)
        p->head = b;
    else
        p->tail->next = b;
    p->tail = b;
}

/* [修改] 進貨：用系統的下一個編號，再呼叫 append_batch */
void add_batch(Store* s , Product* p , int qty , int cost)
{
    append_batch(p , s->next_batch_id , qty , cost);
    s->next_batch_id++;
}

int product_stock(Product* p)
{
    int stock = 0;
    for(Batch* b = p->head ; b != NULL ; b = b->next)
        stock += b->qty;
    return stock;
}

void store_free(Store* s) //free整個商店
{
    while(s->carts != NULL)
        close_cart(s , s->carts);

    Product* p = s->products;
    while(p != NULL)
    {
        Product* next_product = p->next;

        /* 先釋放這個商品的所有批次 */
        Batch* b = p->head;
        while(b != NULL)
        {
            Batch* next_batch = b->next;   /* free 之前先記住下一個 */
            free(b);
            b = next_batch;
        }

        free(p);                           /* 再釋放商品本身（外層） */
        p = next_product;
    }
    s->products = NULL;
}
