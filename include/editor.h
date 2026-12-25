#ifndef Editor_H
#define Editor_H
#include "buffer.h"
#include "undo.h"
#define MODE_NORMAL 0
#define MODE_INSERT 1
#define MODE_COMMAND 2

typedef struct {
Buffer buf; // the text of the file , buf is a strut buffer type
int row, col;  //the cursor position
int want_col;  //we need it in the keys j and k in NORMAL_MODE
int mode; // normal , insert or command
char* filename; //store the file name
char message [128]; //any message you want to print to the user in the screen
char cmd[64]; int cmd_len ; //what has been typed after :
int top_row , left_col; //scroll offset
int pending_d; //see if the comand is one d or dd
int modified; // 1 if the text has been changed
int quit; // when 1 the loop stops
UndoState undo; //undo/ redo data, undo is a strut undostate type
}Editor ;

int editor_init( Editor *e , const char *filename); //Sets every field to a safe start value; copies filename with util_strdup; calls
                                                     //buffer_init and undo_init. Returns 0 / -1.

void editor_free(Editor *e );  //Frees the buffer, the undo data and the filename. 
void editor_set_message(Editor *e, const char *msg ); //Copies msg into e->message safely with snprintf (never overflows).
void editor_clamp_cursor(Editor *e); //Forces a valid cursor: row in [0, count-1]; col in [0, len-1] in NORMAL mode (0
                                    //on an empty line), [0, len] in INSERT mode


#endif