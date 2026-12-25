#include "undo.h"
#include "buffer.h"
#define UNDO_MAX_LEVELS 200
#include <limits.h>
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

static void stack_clear(Snapshot *s, int *count)
{
    if (s == NULL || count == NULL) return;
    for (int i=0; i<*count; i++){
        buffer_free(&(s[i].buf));
    }
    *count = 0;
}

static void snapshot_array_free(int count, Snapshot *s){
    stack_clear(s, &count);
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
    if(!u || !(u->has_pending)) return;
    u->changed=1;
}

static void stack_drop_oldest(Snapshot *arr, int *count)
{
    if (!arr || !count || *count <= 0) return;
    buffer_free(&(arr[0].buf));
    //shifts the rest of the array to the left
    memmove(arr, arr + 1, (size_t)(*count - 1) * sizeof *arr);
    (*count)--;
}

static int stack_push(Snapshot **arr, int *count, int *cap, Snapshot s)
{
    if (!arr || !count || !cap) return -1;
    if (*count == *cap) {
        int newcap=(*cap == 0) ? 8 : (*cap) * 2;
        Snapshot *tmp=realloc(*arr, (size_t)newcap * sizeof(*tmp));
        if (!tmp) return -1;
        *arr=tmp;
        *cap=newcap;
    }
    (*arr)[(*count)++]=s;
    return 0;
}

static int stack_pop(Snapshot *arr, int *count, Snapshot *out)
{
    if(*count == 0) return 1;
    *out = arr[*count - 1]; 
    (*count)--; 
    return 0;
}


void undo_commit(UndoState *u){
    if (!u || !(u->has_pending)) return;
    if (u->changed){
        if(u->undo_count >= UNDO_MAX_LEVELS){ 
            stack_drop_oldest(u->undo, &(u->undo_count));}
        //u->pending.state_id = u->next_id;
        if (stack_push(&u->undo, &u->undo_count, &u->undo_cap, u->pending) == 0) {
            buffer_init(&(u->pending.buf));
            stack_clear(u->redo, &u->redo_count);
            u->current_id = u->next_id++;
        }
        else{
            buffer_free(&u->pending.buf);
        }
    }
    else{
    buffer_free(&u->pending.buf);}
    u->has_pending = 0; 
    u->changed = 0;
}

static int undo_step(UndoState *u, Snapshot **from, int *from_count,
                     Snapshot **to, int *to_count, int *to_cap,
                     Buffer *b, int *row, int *col){
    if(!u || !from || !from_count || !to || !to_count || !to_cap || !b || !row || !col){
            return -1;}

    if(u->has_pending){
        undo_commit(u);}

    if(*from_count <= 0){
        return 1;}    

    Snapshot now;
    if(buffer_clone(b, &now.buf)!=0) return -1;
    now.row=*row;
    now.col=*col;
    now.state_id=u->current_id;
    if(stack_push(to, to_count, to_cap, now)!=0){
        buffer_free(&now.buf); 
        return -1;
    }
    Snapshot target;
    if(stack_pop(*from, from_count, &target)!=0){
        return -1;
    }
     buffer_free(b); 
     *b = target.buf; 
     *row = target.row; 
     *col = target.col; 
     u->current_id = target.state_id; 
     return 0;
 }

int undo_undo(UndoState *u, Buffer *b, int *row, int *col){
    if(!u) return -1;
    return undo_step(u, &u->undo, &u->undo_count, 
        &u->redo, &u->redo_count, &u->redo_cap, b, row, col);
}

int undo_redo(UndoState *u, Buffer *b, int *row, int *col){
    if(!u) return -1;
    return undo_step(u, &u->redo, &u->redo_count, 
        &u->undo, &u->undo_count, &u->undo_cap, b, row, col);
}

void undo_mark_saved(UndoState *u){
    if(!u) return;
    if(u->has_pending)undo_commit(u);
    u->saved_id= u->current_id;
}

int  undo_is_modified(const UndoState *u){
    if(!u) return 0;
    if(u->current_id != u->saved_id) return 1;
    return(u->has_pending && u->changed)? 1:0;
}