#ifndef Util_H
#define Util_H


char*util_strdup(const char*s);   //Returns a malloc'ed copy of s,or NULL on failure
int util_grow_cap(int cap , int need);   //Returns a capacity >= need by doubling cap,or -1 on overflow

#endif
