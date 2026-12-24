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
buffer_free(&(e->buf));
undo_free(&(e->undo));
free(e->filename);
}

void editor_set_message(Editor *e, const char *msg ){
    snprintf(e->message,128 , "%s", msg );
}

void editor_clamp_cursor(Editor *e){
if (e-> row <0 ) e-> row =0 ;
if ((e-> row) >= (e->buf.count) ) e-> row = (e->buf.count) -1 ;
int len=buffer_line_len(&(e->buf) , e-> row);
int max= len; //INSERT MODE 

if((e-> mode == 0) && len >0) //NORMAL MODE
max= len-1;

if (e->col <0 ) e->col =0 ;
else if(e->col > max) e->col =max;
}
