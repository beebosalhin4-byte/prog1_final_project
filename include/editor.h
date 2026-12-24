#ifndef Editor_H
#define Editor_H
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

int editor_init( Editor *e , const char *filename); //Sets every field to a safe start value; copies filename with util_strdup; calls
                                                     //buffer_init and undo_init. Returns 0 / -1.

void editor_free(Editor *e );  //Frees the buffer, the undo data and the filename. 
void editor_set_message(Editor *e, const char *msg ); //Copies msg into e->message safely with snprintf (never overflows).
void editor_clamp_cursor(Editor *e); //Forces a valid cursor: row in [0, count-1]; col in [0, len-1] in NORMAL mode (0
                                    //on an empty line), [0, len] in INSERT mode


#endif