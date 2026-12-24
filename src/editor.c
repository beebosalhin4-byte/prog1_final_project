#include "undo.h"
#include "buffer.h"
#include "editor.h"
#include "util.h"
#include<limits.h>
#include<stdlib.h>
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