#include "editor.h"
#include "undo.h"
#include "buffer.h"
#include "vim_io.h"
#include "insert.h"

void insert_handle_key(Editor*e ,int key){
switch(key){

case VIM_KEY_ENTER :{
if(buffer_split_line(&(e->buf) , e->row , e->col )== -1)
editor_set_message(e,"ERROR: can not split the line");
else {
e->col=0;
e->row++;
e->modified=1;
undo_mark_changed(&(e->undo));
}
break;
}

case VIM_KEY_BACKSPACE :{
if((e->col==0) && (e->row>0) ) {
int len =buffer_line_len(&(e->buf) ,  e->row-1);
if(buffer_join(&(e->buf) ,  e->row)== -1)
editor_set_message(e,"ERROR: can not join lines");
else {
e->modified=1;
undo_mark_changed(&(e->undo));
e->col=len;
e->row--;}
}
else if(e->col>0) {
if(buffer_delete_char(&(e->buf) ,  e->row, e->col-1)== -1)
editor_set_message(e,"ERROR: can not delete char");
else {
e->modified=1;
undo_mark_changed(&(e->undo));
e->col--;}
}
break;
}

case VIM_KEY_ESC:{
e->mode=MODE_NORMAL;
if((e->col)>0) e->col--;
e->want_col=e->col; 
undo_commit(&(e->undo));
break;
}
default :
if(!(key >= 32 || key <= 126)) break;
if(buffer_insert_char(&(e->buf) ,  e->row, e->col , key )== -1)
editor_set_message(e,"ERROR: can not insert char");
else {e->col++; e->modified=1;undo_mark_changed(&(e->undo));}
break;
}
editor_clamp_cursor(e);

}