#include "editor.h"
#include "undo.h"
#include "buffer.h"
#include<limits.h>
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
    {e->col=0; e->modified=1; e->mode=1; e->want_col=0;
editor_clamp_cursor(e);}
else 
undo_commit(&(e->undo));

break;}

case ('o') :{ int at=1+e->row;
undo_begin(&(e->undo), &(e->buf), e->row, e->col);
if(buffer_insert_line(&(e->buf) ,at , "")==0) 
    {e->col=0; e->want_col=0; e->row=at; e->modified=1; e->mode=1; 
editor_clamp_cursor(e);}
else
undo_commit(&(e->undo));

break;}




}







}

