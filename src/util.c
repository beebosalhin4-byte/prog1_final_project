#include "util.h"

#include <limits.h>
#include <stdlib.h>
#include <string.h>

char*util_strdup(const char*s)
{
char*copy;
if(s == NULL) 
  return NULL;
copy = malloc(strlen(s) + 1);
if(copy != NULL) 
  strcpy(copy , s);
return copy;
}

int util_grow_cap(int cap , int need)
{
if(need < 0 || need > INT_MAX / 2) 
  return -1;
if(cap < 16) 
  cap = 16;
while(cap < need) 
{
  cap = cap * 2;
}
return cap;
}
