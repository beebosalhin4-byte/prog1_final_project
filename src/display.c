#include "vim_io.h"
#include "display.h"
#include <stdlib.h>

#define DISPLAY_ROWS 24
#define DISPLAY_COLS 80
/*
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
}Editor ;*/

//e->left_col and e->top_row are the buffer indeces on the edges of the screen
//e->col and e->row are the cursor jump
//cols(Screen wedth)=col-left_col +1 and same for the rows
void display_scroll_to_cursor(Editor *e){
    if(!e){return;}

    //vertical
    int rows = (DISPLAY_ROWS >1)? DISPLAY_ROWS -1: 1;
    //scroll up
    if(e->row < e->top_row){
        e->top_row = e->row;
    }//scroll down
    else if((e->row - e->top_row +1)> rows){
        e->top_row=(e->row +1-rows);
    }
    if(e->top_row <0){
        e->top_row=0;
    }

    //horizontal
    int cols= (DISPLAY_COLS >1)? DISPLAY_COLS -1:1;
    //right
    if(e->col < (e->left_col)){
        e->left_col=e->col;
    }//left
    else if((e->col-e->left_col+1)>cols){
        e->left_col = e->col-cols+1;
    }
    if(e->left_col <0){
        e->left_col=0;
    }
}

void display_draw(const Editor *e){
    if(!e){return;}
    int rows=(DISPLAY_ROWS >1)? DISPLAY_ROWS -1: 1;
    
}
