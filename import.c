#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "commands.h"
#include "util.h"

/* 讀取庫存檔 建立商品與批次 */
void cmd_import(Store* s , const char* line)
{
    char cmd[32];
    char filename[128];
    char buf[256];                 /* 放檔案裡讀到的一行 */
    int count = 0;                 /* 匯入了幾個批次 */

    /* 拆出檔名 */
    sscanf(line , "%s %s" , cmd , filename);

    /* 開啟檔案*/
    FILE* fp = fopen(filename , "r");
    if(fp == NULL)
    {
        printf("ERR FILE_OPEN\n");
        return;
    }

    while(fgets(buf , sizeof(buf) , fp) != NULL)
    {
        /* 去掉行尾的 \n 跟\r */
        trim_newline(buf);

        /* 找分隔符號的位置 */
        char* p1 = strstr(buf , "###");
        char* p2 = strstr(buf , "@@@");
        char* p3 = strstr(buf , "&&&");

        char id[16];
        char name[32];

        /* 切出 ID：(從行首到 ### ) */
        int id_len = p1 - buf;
        strncpy(id , buf , id_len);
        id[id_len] = '\0';                  /* 補 '\0' */

        /* 切出名稱：(### 之後到 @@@ 之前) */
        int name_len = p2 - (p1 + 3);
        strncpy(name , p1 + 3 , name_len);
        name[name_len] = '\0';

        /* 數量與成本(atoi 遇到非數字就停，所以直接從符號後面讀) */
        int qty = atoi(p2 + 3);
        int cost = atoi(p3 + 3);

        /* 商品已存在就接續批次，不存在才建立 */
        Product* p = find_product(s , id);
        if(p == NULL)
            p = add_product(s , id , name);

        add_batch(s , p , qty , cost);      /* 每一行都是獨立的一批，不合併 */
        count++;
    }

    fclose(fp);
    printf("OK IMPORT %d\n" , count);
}
