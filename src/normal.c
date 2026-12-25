#include "editor.h"
#include "undo.h"
#include "buffer.h"
#include "vim_io.h"
#include "normal.h"
#include<limits.h>
#include<math.h>
#include<stdlib.h>
#include<stdio.h>
#include<string.h>

void normal_handle_key(Editor*e ,int key){
int was_pending = e->pending_d;
e->pending_d =0;
switch( key ){

case ('x') :{
undo_begin(&(e->undo), &(e->buf), e->row, e->col);
if(buffer_delete_char( &(e->buf), e->row , e->col)==0) 
    e->modified=1; 
undo_commit(&(e->undo));
editor_clamp_cursor(e);
e->want_col=e->col;
break;}

case('d'):{ 
if(!was_pending) {e->pending_d =1; break;}
undo_begin(&(e->undo), &(e->buf), e->row, e->col);
if((buffer_delete_line(&(e->buf) , e->row))==0)
    e->modified=1;
undo_commit(&(e->undo));
editor_clamp_cursor(e);
e->want_col=e->col;
break;}

case ('O') :{ 
undo_begin(&(e->undo), &(e->buf), e->row, e->col);
if(buffer_insert_line(&(e->buf) , e->row , "")==0) 
    {e->col=0; e->modified=1; e->mode=MODE_INSERT; e->want_col=0;}
else 
undo_commit(&(e->undo));
editor_clamp_cursor(e);
break;}

case ('o') :{ int at=1+e->row;
undo_begin(&(e->undo), &(e->buf), e->row, e->col);
if(buffer_insert_line(&(e->buf) ,at , "")==0) 
    {e->col=0; e->want_col=0; e->row=at; e->modified=1; e->mode=MODE_INSERT; }
else
undo_commit(&(e->undo));
editor_clamp_cursor(e);
break;}
  
case ('h') :{
if(e->col>0)
{e->col=e->col-1;
e->want_col=e->col;}
editor_clamp_cursor(e);
break;}

case ('l') :{
int len=buffer_line_len(&(e->buf) , e-> row);
if(e->col < (len-1))
{e->col=e->col+1;
e->want_col=e->col;}
editor_clamp_cursor(e);
break;}

case ('j') :{
int len=buffer_line_len(&(e->buf) , (e->row)+1);
if((e-> row) < (e->buf.count))
{e->row=e->row+1; e->col=(e->want_col)> (len-1) ? (len-1):(e->want_col) ;}
editor_clamp_cursor(e);
break;}

case ('k') :{
int len=buffer_line_len(&(e->buf) , (e->row)-1);
if((e-> row) > 0)
{e->row=e->row-1; e->col=(e->want_col)> (len-1) ? (len-1):(e->want_col) ;}
editor_clamp_cursor(e);
break;}


case ('i') :{
undo_begin(&(e->undo), &(e->buf), e->row, e->col);
e->mode= MODE_INSERT;
editor_clamp_cursor(e);
break;
}

case ('a') :{
int len=buffer_line_len(&(e->buf) , (e->row));
if(len>0) e->col=e->col+1;
undo_begin(&(e->undo), &(e->buf), e->row, e->col);
e->mode= MODE_INSERT;
editor_clamp_cursor(e);
break;
}

case ('u') :{
if(undo_undo(&(e->undo),&(e->buf),&(e->row) ,&(e->col)) == -1)
editor_set_message(e, "Already at oldest change");
else{editor_clamp_cursor(e);
e->want_col=e->col;}
break;
}

case VIM_KEY_CTRL_R :{
if(undo_redo(&(e->undo),&(e->buf),&(e->row) ,&(e->col)) == -1)
editor_set_message(e, "Already at newest change");
else{editor_clamp_cursor(e);
e->want_col=e->col;}
break;
}
 
case (':') :{
e->cmd[0]='\0';
e->mode= MODE_COMMAND;
editor_clamp_cursor(e);
break;
}



}
}




