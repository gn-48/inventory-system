#include <stdio.h>
#include <string.h>
#include "commands.h"

/*設定促銷  (系統只存一個促銷） */
void cmd_promo(Store* s , const char* line)
{
    char cmd[32];
    char a[32];
    char b[32];
    int n;
    int p;

    sscanf(line , "%s %s %d %s %d" , cmd , a , &n , b , &p);

    strcpy(s->promo_a , a);
    s->promo_n = n;
    strcpy(s->promo_b , b);
    s->promo_p = p;
    s->has_promo = 1;

    printf("OK PROMO\n");
}
