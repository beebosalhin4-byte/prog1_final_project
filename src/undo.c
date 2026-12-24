#include "undo.h"
#include "buffer.h"
#define UNDO_MAX_LEVELS 200

#include<limits.h>
#include<stdlib.h>
#include<string.h>


void undo_init(UndoState *u){
    if (!u) return;
    u->undo=NULL;
    u->undo_count=0;
    u->undo_cap=0;

    u->redo=NULL;
    u->redo_count=0;
    u->redo_cap=0;

    buffer_init(&(u->pending.buf));
    u->pending.row=0;
    u->pending.col=0;
    u->pending.state_id=0;

    u->has_pending=0;
    u->changed=0;

    u->current_id=0;
    u->saved_id=0;
    u->next_id=1;
}

static void snapshot_array_free(int count, Snapshot *s){
    if (s == NULL) return;
    for (int i=0; i<count; i++){
        buffer_free(&(s[i].buf));
    }
    free(s);
}

void undo_free(UndoState *u){
    if (!u) return;
    snapshot_array_free(u->undo_count, u->undo);
    snapshot_array_free(u->redo_count, u->redo);
    buffer_free(&(u->pending.buf));
    undo_init(u);
}


int undo_begin(UndoState *u, const Buffer *b, int row, int col)
{
    if (!u || !b) return -1;
    if (u->has_pending){
        buffer_free(&u->pending.buf); 
        u->has_pending=0; //from previous insert session
    }
    //copy the current into pending
    if (buffer_clone(b, &u->pending.buf) != 0) return -1;
    u->pending.row = row;
    u->pending.col = col; 
    u->pending.state_id = u->current_id;
    u->has_pending = 1; 
    u->changed = 0; 
    return 0;
}

void undo_mark_changed(UndoState *u) {
    if(!u && u->has_pending) u->changed=1;
}
void undo_commit(UndoState *u){
    if (!u || !(u->has_pending)) return;
    if (u->changed){

    }
}

int undo_undo(UndoState *u, Buffer *b, int *row, int *col)
{
}

int undo_redo(UndoState *u, Buffer *b, int *row, int *col)
{

}

void undo_mark_saved(UndoState *u) {

 }
int  undo_is_modified(const UndoState *u) {

}