#ifndef Undo_H
#define Undo_H
#define UNDO_MAX_LEVELS 200

#include "buffer.h"

typedef struct {
    Buffer buf;       
    int row;          
    int col;
    int state_id;  
} Snapshot;

typedef struct {
    Snapshot *undo;//undo stack
    int undo_count;
    int undo_cap;

    Snapshot *redo;//redo stack
    int redo_count;
    int redo_cap;

    Snapshot pending;//copy taken by undo_begin, kept until undo_commit
    int has_pending;
    int changed;//set by undo_mark_changed

    int current_id;//id of the current text state
    int saved_id;//id of the state that is on disk
    int next_id;
} UndoState;


//we can't undo/redo unless we are in normal mode

void undo_init(UndoState *u); //called at the beginning of editing session
void undo_free(UndoState *u); //called at the end of the editing session

int  undo_begin(UndoState *u, const Buffer *b, int row, int col);/*called with i or a (insert mode) and before any normal mode 
                                                                edit (dd, x..etc) per insert session*/

void undo_mark_changed(UndoState *u); //called with every keystroke that actually affect the buffer
void undo_commit(UndoState *u); //called when esc is used to return to normal mode (after an insert session)

int  undo_undo(UndoState *u, Buffer *b, int *row, int *col); //called on u in normal mode & returns 0 done, 1 empty, -1 error
int  undo_redo(UndoState *u, Buffer *b, int *row, int *col); //called on CTRL-r in normal mode & returns 0 done, 1 empty, -1 error
void undo_mark_saved(UndoState *u); // called after :w writes the file successfully
int  undo_is_modified(const UndoState *u);// called when checking/displaying modified status (e.g., [+] or :q warning)

#endif