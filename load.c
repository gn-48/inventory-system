#include <stdio.h>
#include <string.h>
#include "commands.h"
#include "util.h"

/* 讀一行到 buf 並去掉換行  讀不到就把 buf 清成空字串 */
static void next_line(FILE* fp , char* buf , int size)
{
    if(fgets(buf , size , fp) == NULL)
        buf[0] = '\0';
    trim_newline(buf);
}

/* 讀 PRODUCTS 區段  每個商品兩行 第二行是整行的名稱 */
static void load_products(Store* s , FILE* fp)
{
    char buf[256];
    char pid[32];
    int count;
    int price;

    next_line(fp , buf , sizeof(buf));
    sscanf(buf , "%*s %d" , &count);               /* 讀數量 */

    for(int i=0 ; i<count ; i++)
    {
        next_line(fp , buf , sizeof(buf));
        sscanf(buf , "%s %d" , pid , &price);

        next_line(fp , buf , sizeof(buf));         /* 名稱整行讀入 */
        Product* p = add_product(s , pid , buf);
        p->price = price;
    }
}

/* 讀 PROMO 區段：數量是 1 才有下一行 */
static void load_promo(Store* s , FILE* fp)
{
    char buf[256];
    int count;

    next_line(fp , buf , sizeof(buf));
    sscanf(buf , "%*s %d" , &count);

    if(count == 1)
    {
        next_line(fp , buf , sizeof(buf));
        sscanf(buf , "%s %d %s %d" , s->promo_a , &s->promo_n , s->promo_b , &s->promo_p);
        s->has_promo = 1;
    }
}

/* 讀 BATCHES 區段：每批用 append_batch 接回去   保留存檔編號 跟 FIFO 順序 */
static void load_batches(Store* s , FILE* fp)
{
    char buf[256];
    char pid[32];
    int count;
    int id;
    int qty;
    int cost;

    next_line(fp , buf , sizeof(buf));
    sscanf(buf , "%*s %d" , &count);

    for(int i=0 ; i<count ; i++)
    {
        next_line(fp , buf , sizeof(buf));
        sscanf(buf , "%s %d %d %d" , pid , &id , &qty , &cost);
        append_batch(find_product(s , pid) , id , qty , cost);
    }
}

/* 用檔案的資料取代目前所有資料  關閉購物車 */
void cmd_load(Store* s , const char* line)
{
    char cmd[32];
    char filename[128];
    char buf[256];

    sscanf(line , "%s %s" , cmd , filename);

    /* 先開檔：打不開就報錯 */
    FILE* fp = fopen(filename , "r");
    if(fp == NULL)
    {
        printf("ERR FILE_OPEN\n");
        return;
    }

    store_free(s);                                  /* 清掉舊資料*/
    store_init(s);                                  /* 回到起始狀態 */

    next_line(fp , buf , sizeof(buf));
    sscanf(buf , "%*s %d" , &s->next_batch_id);     /*照存檔的值 */

    load_products(s , fp);
    load_promo(s , fp);

    next_line(fp , buf , sizeof(buf));
    sscanf(buf , "%*s %d %d %d" , &s->revenue , &s->cogs , &s->gift_cost);     /* TOTALS */

    load_batches(s , fp);

    fclose(fp);
    printf("OK LOAD\n");
}
