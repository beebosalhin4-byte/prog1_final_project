#ifndef editor_H
#define editor_H
#include "buffer.h"
#include "undo.h"

typedef struct {
Buffer buf;
int row, col;
int want_col;
int mode;
char* filename;
char message [128];
char cmd[64]; int cmd_len ;
int top_row , left_col;
int pending_d;
int modified;
int quit;
UndoState undo;
}Editor ;

int editor_init( Editor *e , const char *filename);
void editor_free(Editor *e );
void editor_set_message(Editor *e, const char *msg );
void editor_clamp_cursor(Editor *e);


#endif