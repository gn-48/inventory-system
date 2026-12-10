#ifndef STORE_H
#define STORE_H
/*  購物車裡的品項(哪個商品、買幾個) */
typedef struct CartItem {
    char pid[16];              /* 商品 ID */
    int qty;                   /* 數量 */
    struct CartItem* next;
} CartItem;

typedef struct Cart {
    char id[16];               /* 購物車 ID */
    CartItem* items;           /* 品項串列 */
    struct Cart* next;
} Cart;

 //批次
typedef struct Batch {
    int id;
    int qty;
    int cost;
    struct Batch* next;
} Batch;

typedef struct Product {
    char id[16];
    char name[32];
    int price;
    struct Product* next;
    Batch* head; //最新批次貨物
    Batch* tail;   //最舊的
} Product;

typedef struct Store { //管理商店裡要處理的項目
    Product* products;
    int next_batch_id;  //管理第幾批次
    int revenue;               /* 累計營收 */
    int cogs;                  /*  累計銷貨成本 */
    int gift_cost;             /*  累計贈品成本 */
    Cart* carts;   /* 購物車*/
    int has_promo;             /*  1 = 有促銷  0 = 沒有 */
    char promo_a[16];          /* 條件商品 A */
    int promo_n;               /* A 至少要買 N 個 */
    char promo_b[16];          /* 打折商品 B */
    int promo_p;               /*  B 賣原價的 P% */
} Store;

void store_init(Store* s);
Product* find_product(Store* s , const char* id);
Product* add_product(Store* s , const char* id , const char* name);
void add_batch(Store* s , Product* p , int qty , int cost);
void append_batch(Product* p , int id , int qty , int cost);     /*  接上「指定編號」的批次 */
void store_free(Store* s);
int take_fifo(Product* p , int qty); //回傳總成本

int product_stock(Product* p); //算庫存量


#endif
