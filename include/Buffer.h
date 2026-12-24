#ifndef Buffer_H
#define Buffer_H

typedef struct{
    char*text;
    int len;
    int cap;
}Line;

typedef struct{
    Line*lines;
    int count;
    int cap;
    int is_empty;
}Buffer;

void buffer_init(Buffer*b);  //opening the editor
void buffer_free(Buffer*b);  // quitting editor( to avoid memory leakage)
int buffer_clone(const Buffer*src , Buffer*dst);   //saving a snapshot for undo  
int buffer_line_len(const Buffer*b , int row);    // moving the cursor
int buffer_insert_char(Buffer*b , int row , int col , char ch);  // typing a letter 
int buffer_delete_char(Buffer*b , int row , int col);  // removing a character
int buffer_split_line(Buffer*b , int row , int col);   //pressing Enter
int buffer_join(Buffer*b , int row);    //joining 2 words (as deleting the space between them)
int buffer_insert_line(Buffer*b , int at , const char*text);  // adding a line at the position "at"
int buffer_delete_line(Buffer*b , int row); //  delete a whole line

#endif