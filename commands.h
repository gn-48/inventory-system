#ifndef COMMANDS_H
#define COMMANDS_H

#include "store.h"

void cmd_price(Store* s , const char* line);
void cmd_import(Store* s , const char* line);
void cmd_query(Store* s , const char* line);
void cmd_report(Store* s , const char* line);
void cmd_checkout(Store* s , const char* line);
void cmd_cart(Store* s , const char* line);
void cmd_add(Store* s , const char* line);
void cmd_promo(Store* s , const char* line);
void cmd_save(Store* s , const char* line);
void cmd_load(Store* s , const char* line);

#endif
