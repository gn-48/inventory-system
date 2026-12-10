#include <string.h>
#include "util.h"

void trim_newline(char* s)
{
    int len = strlen(s);
    while(len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r'))
    {
        s[len - 1] = '\0';
        len--;
    }
}
