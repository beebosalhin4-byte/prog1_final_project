#include "undo.h"
#include "buffer.h"
#include "editor.h"
#include "util.h"
#include<limits.h>
#include<stdlib.h>
#include<stdio.h>
#include<string.h>


int editor_init(Editor *e, const char *filename)
{
e->row= e->col= e->mode= e->quit= e->want_col= e->pending_d = e-> modified = e-> cmd_len= e-> top_row= e->left_col= 0;

e->message[0]='\0';
e->cmd[0]='\0';
e->filename=util_strdup(filename);
if(e->filename==NULL)
{return -1;}

buffer_init(&(e->buf));
undo_init(&(e->undo)); 


return 0;

}

void editor_free(Editor *e){
free(&(e->buf));
free(&(e->undo));
free(e->filename);
}

void editor_set_message(Editor *e, const char *msg ){
    snprintf(e->message,128 , "%s", msg );
}

void editor_clamp_cursor(Editor *e){
e->row = (e->buf.count -1);  int x=buffer_line_len(&e->buf , e->row); 
if (e-> mode ==0) e->col = x-1;
else if (e-> mode ==1) e->col = x;
else if (e->buf.is_empty == 1) e->col = 0;
}
