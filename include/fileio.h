//The #ifndef, #define, and #endif lines: include guard. 
//They prevent the file from being included more than once by mistake

/*The first time the file is included, CALC_H is not defined yet, 
so #ifndef lets the code in, and #define defines CALC_H. If the file is 
included again, CALC_H is already defined, so #ifndef skips everything up to #endif*/

#ifndef FILEIO_H
#define FILEIO_H

#include <stddef.h>
#include "buffer.h"

int file_load(const char *path, Buffer *buf, char *err, size_t err_size);
int file_save(const char *path, const Buffer *buf, char *err, size_t err_size);

#endif