#include <stdio.h>
#include "commands.h"

/* PRODUCTS 區段： 1. 數量  2. 商品兩行（「ID 價格、名稱） */
static void save_products(Store* s , FILE* fp)
{
    int count = 0;
    for(Product* p = s->products ; p != NULL ; p = p->next)
        count++;

    fprintf(fp , "PRODUCTS %d\n" , count);
    for(Product* p = s->products ; p != NULL ; p = p->next)
    {
        fprintf(fp , "%s %d\n" , p->id , p->price);
        fprintf(fp , "%s\n" , p->name);
    }
}

/* PROMO 區段：沒有促銷-> PROMO 0 不寫下一行 */
static void save_promo(Store* s , FILE* fp)
{
    fprintf(fp , "PROMO %d\n" , s->has_promo);
    if(s->has_promo == 1)
        fprintf(fp , "%s %d %s %d\n" , s->promo_a , s->promo_n , s->promo_b , s->promo_p);
}

/*  BATCHES 區段： 1. 總數，2. 商品ID  2. FIFO 順序  每批一行 */
static void save_batches(Store* s , FILE* fp)
{
    int count = 0;
    for(Product* p = s->products ; p != NULL ; p = p->next)
    {
        for(Batch* b = p->head ; b != NULL ; b = b->next)
        {
            if(b->qty > 0)
                count++;
        }
    }

    fprintf(fp , "BATCHES %d\n" , count);
    for(Product* p = s->products ; p != NULL ; p = p->next)
    {
        for(Batch* b = p->head ; b != NULL ; b = b->next)
        {
            if(b->qty > 0)
                fprintf(fp , "%s %d %d %d\n" , p->id , b->id , b->qty , b->cost);
        }
    }
}

/*把系統資料存成文字檔（購物車不存、不改任何資料） */
void cmd_save(Store* s , const char* line)
{
    char cmd[32];
    char filename[128];

    sscanf(line , "%s %s" , cmd , filename);

    FILE* fp = fopen(filename , "w");
    if(fp == NULL)
    {
        printf("ERR FILE_OPEN\n");
        return;
    }

    fprintf(fp , "NEXT_BATCH %d\n" , s->next_batch_id);
    save_products(s , fp);
    save_promo(s , fp);
    fprintf(fp , "TOTALS %d %d %d\n" , s->revenue , s->cogs , s->gift_cost);
    save_batches(s , fp);

    fclose(fp);
    printf("OK SAVE\n");
}
