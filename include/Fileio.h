#ifndef FILEIO_H
#define FILEIO_H

#include "include/buffer.h"

int file_load(const char*name , Buffer*b , char*err , int errsize);   //Loads a file
int file_save(const char*name , const Buffer*b , char*err , int errsize);   //Saves the buffer

#endif