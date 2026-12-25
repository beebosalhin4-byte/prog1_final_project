#include"buffer.h"

#include<limits.h>
#include<stdlib.h>
#include<string.h>

void buffer_init(Buffer*b)
{
if (b == NULL) 
  return;
b->lines = NULL;
b->count = 0;
b->cap = 0;
b->is_empty = 1;
}

static int grow_cap(int cap , int need)
{
if(need < 0)
  return -1;
if(cap < 16)
  cap = 16;
while (cap < need)
{
  if(cap > INT_MAX/2)
    return -1;
  cap *= 2;    
}    
return cap;
}

static int valid_row(const Buffer*b , int row)
{
  return b != NULL && row >= 0 && row < (*b).count;
}

static int line_reserve(Line*l , int need)
{
int cap;
char*p;
if (need < 0 || need == INT_MAX)
  return -1;
if(need + 1 <= (*l).cap)
  return 0;
cap = grow_cap((*l).cap , need + 1);
if(cap < 0)
  return -1;
p = realloc(l->text , (size_t)cap);
if (p == NULL)
  return -1; 
(*l).text = p;
(*l).cap = cap;
return 0;  
}

void buffer_free(Buffer*b)
{
int i;
if(b == NULL)
  return;
for(i=0 ; i < (*b).count ; i++)
  free((*b).lines[i].text);
free((*b).lines);
buffer_init(b);      
}

int buffer_clone(const Buffer*src , Buffer*dst)
{
int i;
if(src == NULL || dst == NULL || src == dst)
  return -1;
buffer_init(dst);
for(i = 0 ; i < (*src).count ; i++)
{
  if (buffer_insert_line(dst , i , (*src).lines[i].text) != 0)
  {
    buffer_free(dst);
    return -1;  
  }        
}    
(*dst).is_empty = (*src).is_empty;
return 0;
}

int buffer_line_len(const Buffer*b , int row)
{
  return valid_row(b , row)?(*b).lines[row].len:0 ;     
}

int buffer_insert_char(Buffer*b , int row, int col ,char ch)
{
Line*l;
if(!valid_row(b , row) || ch == '\0' || ch == '\n')
  return -1;
l = &b->lines[row];
if(col < 0 || col > (*l).len || line_reserve(l , l->len + 1) != 0)
  return -1;
memmove(l->text + col + 1 , l->text + col , (size_t)(l->len - col + 1));
l->text[col] = ch;
l->len++;
b->is_empty = 0;
return 0;
}

int buffer_delete_char(Buffer*b , int row , int col)
{
Line*l;
if(!valid_row(b , row))
  return -1;
l = &b->lines[row];
if(col < 0 || col >= l->len)
  return -1;
memmove(l->text + col ,l->text + col + 1 , (size_t)(l->len - col));
l->len--;
return 0;
}

int buffer_insert_line(Buffer*b , int at , const char*text)
{
Line line = {NULL , 0 , 0};
size_t n;
if(b == NULL || text == NULL || at < 0 || at > b->count || b->count == INT_MAX)
  return -1;
n = strlen(text);
if(n >= INT_MAX || line_reserve(&line , (int)n) != 0)
  return -1;
memcpy(line.text , text , n + 1);
line.len = (int)n;
if(b->count + 1 > b->cap) 
{
  int cap = grow_cap(b->cap , b->count + 1);
  Line*p = NULL;
  if(cap > 0)
    p = realloc(b->lines , (size_t)cap*sizeof*p);
  if(p == NULL) 
{
    free(line.text);
    return -1;
}
  b->lines = p;
  b->cap = cap;
}
memmove(b->lines + at + 1 , b->lines + at , (size_t)(b->count - at)*sizeof*b->lines);
b->lines[at] = line;
b->count++;
b->is_empty = 0;
return 0;
}

int buffer_delete_line(Buffer*b , int row)
{
if(!valid_row(b, row))
  return -1;
if(b->count == 1) 
{
  if (b->lines[0].text)
    b->lines[0].text[0] = '\0';
  b->lines[0].len = 0;
  b->is_empty = 1;
  return 0;
}
free(b->lines[row].text);
memmove(b->lines + row , b->lines + row + 1 , (size_t)(b->count - row - 1)*sizeof*b->lines);
b->count--;
return 0;
}

int buffer_split_line(Buffer*b , int row , int col)
{
  if(!valid_row(b , row) || col < 0 || col > b->lines[row].len)
    return -1;
  if(buffer_insert_line(b, row + 1 , b->lines[row].text + col) != 0)
    return -1;
  b->lines[row].text[col] = '\0';
  b->lines[row].len = col;
  return 0;
}

int buffer_join(Buffer *b , int row)
{
  Line *prev , *cur;
if(!valid_row(b, row) || row < 1)
  return -1;
prev = &b->lines[row - 1];
cur = &b->lines[row];
if (prev->len > INT_MAX - cur->len || line_reserve(prev, prev->len + cur->len) != 0)
  return -1;
memcpy(prev->text + prev->len, cur->text, (size_t)cur->len + 1);
prev->len += cur->len;
b->is_empty = 0;
return buffer_delete_line(b, row);
}