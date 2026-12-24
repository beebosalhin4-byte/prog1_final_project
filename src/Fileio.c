#include "fileio.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int file_load(const char*name , Buffer*b , char*err , int errsize)
{
FILE*f;
int ch , row = 0 , new_line = 1 , has_bytes = 0 ,  failed = 0;
f = fopen(name, "rb");
if(f == NULL) 
{
  if(errno == ENOENT && buffer_insert_line(b , 0 , "") == 0) 
  {
    b->is_empty = 1;
    return 1;
  }
  snprintf(err, errsize, "cannot open file");
  return -1;
}
while(!failed && (ch = fgetc(f)) != EOF) 
{
  has_bytes = 1;
  if(ch == '\0') 
    failed = 1;
  else if(new_line && buffer_insert_line(b , row , "") != 0)
    failed = 1;
  else if(ch == '\n') 
  {
    row++;
    new_line = 1;
  } 
  else 
  {
    new_line = 0;
    if(buffer_insert_char(b , row , buffer_line_len(b , row) , (char)ch) != 0) 
      failed = 1;
  }
}  
if(ferror(f)) 
  failed = 1;
fclose(f);
if(!failed && b->count == 0 && buffer_insert_line(b , 0 , "") != 0) 
  failed = 1;
if(failed) 
  {
    buffer_free(b);
    snprintf(err , errsize , "cannot read file");
    return -1;
  }
b->is_empty = !has_bytes;
return 0;
}

static int write_file(const char*name , const Buffer*b)
{
FILE*f;
int i , failed = 0;
f = fopen(name , "wb");
if(f == NULL) 
  return -1;
if(!(b->is_empty && b->count == 1 && b->lines[0].len == 0)) 
{
  for(i = 0 ; i < b->count ; i++) 
  {
    fputs(b->lines[i].text, f);
    fputc('\n', f);
  }
}
if(ferror(f))
  failed = 1;
if(fclose(f) != 0) 
  failed = 1;
if(failed) 
{
  remove(name);
  return -1;
}
return 0;
}

static int is_read_only(const char*name)
{
FILE*f;
f = fopen(name , "rb");
if(f == NULL) 
  return 0;
fclose(f);
f = fopen(name , "r+b");
if(f == NULL) 
  return 1;
fclose(f);
return 0;
}

int file_save(const char*name , const Buffer*b , char*err , int errsize)
{
char*tmp;
if(is_read_only(name)) 
{
  snprintf(err , errsize , "file is read-only");
  return -1;
}
tmp = malloc(strlen(name) + 5);
if(tmp == NULL) 
{
  snprintf(err , errsize , "out of memory");
  return -1;
}
strcpy(tmp , name);
strcat(tmp , ".tmp");
if(write_file(tmp, b) != 0) 
{
  snprintf(err , errsize , "cannot write file");
  free(tmp);
  return -1;
}
#ifdef _WIN32
   remove(name);
#endif
if(rename(tmp , name) != 0) 
{
  snprintf(err , errsize , "cannot replace file, text is in the .tmp file");
  free(tmp);
  return -1;
}
free(tmp);
return 0;
}