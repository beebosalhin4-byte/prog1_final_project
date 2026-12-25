#include "vim_io.h"
#include "display.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define DISPLAY_ROWS 5 //24 previously
#define DISPLAY_COLS 80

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
//get the max of 2 ints
static int clamp_int(int v, int lo, int hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

void display_draw(const Editor *e){
    if(!e){return;}
    int rows=(DISPLAY_ROWS >1)? DISPLAY_ROWS -1: 1;
    clear_screen();
    for(int r=0;r<rows;r++){
        int file_row=e->top_row +r;
        move_cursor(r+1,1);

        if(file_row >=0 && file_row < e->buf.count){
            Line row = e->buf.lines[file_row];
            const char *line=row.text;
            size_t len=line? strlen(line):0;

            if(line && e->left_col >=0 && (size_t)e->left_col <len){
                size_t avail = len -(size_t)e->left_col;
                size_t n= avail < (size_t)DISPLAY_COLS? avail: (size_t)DISPLAY_COLS;
                fwrite(line + e->left_col, 1, n, stdout);
            }
        }
        else{
            printf("~");
        }
    }
    move_cursor(rows+1,1);
    int cur_r = clamp_int(e->row - e->top_row, 0, rows > 0 ? rows - 1 : 0);
    int cur_c = clamp_int(e->col - e->left_col, 0, DISPLAY_COLS > 0 ? DISPLAY_COLS - 1 : 0);
    move_cursor(cur_r + 1, cur_c + 1);

}
