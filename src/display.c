#include "vim_io.h"
#include "display.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define DISPLAY_ROWS 10 //24 previously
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
    int cols= ((size_t)DISPLAY_COLS>1)? (size_t)DISPLAY_COLS -1: 1;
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
//get the v within the range [lo, hi]
static int clamp_int(int v, int lo, int hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

static void print_status_line(const Editor *e, const char *mode_label){
    size_t cap = ((size_t)DISPLAY_COLS > 0) ? (size_t)DISPLAY_COLS + 1 : 2;
    char *bar = malloc(cap);
    if (!bar) return;

    const char *name = (e->filename != NULL && e->filename[0] != '\0')? 
        e->filename: "[No Name]";

    const char *mod = e->modified ? " [+]" : "";
    const char *msg = e->message ? e->message : "";

    int max_cols = ((size_t)DISPLAY_COLS > 1) ? ((size_t)DISPLAY_COLS - 1) : 1;

    snprintf(bar, cap, "-- %s -- %s%s (%d,%d) %s",
             mode_label, name, mod, e->row + 1, e->col + 1, msg);
    printf("%.*s", max_cols, bar);
    free(bar);
}


void display_draw(const Editor *e){
    if(!e){return;}
    int rows=(DISPLAY_ROWS >1)? DISPLAY_ROWS -1: 1;
    clear_screen();
    for(int r=0;r<rows;r++){
        int file_row=e->top_row +r;
        move_cursor(r+1,1);

        //remember left_col and top_row are just pointers 
        //to the parts in the buffer that will be displayed on tehe screen

        //check if the current file_row is suitable
        if(e->buf.lines != NULL && file_row >= 0 && file_row < e->buf.count){
            Line row = e->buf.lines[file_row];
            const char *line=row.text;
            size_t len=line? strlen(line):0;
            
            //check if the current left_col is suitable
            if(line && e->left_col >=0 && (size_t)e->left_col <len){
                //remaining chars on  the line when starting to display from left_col
                size_t avail = len -(size_t)e->left_col;
                size_t n= avail < (size_t)DISPLAY_COLS? avail: (size_t)DISPLAY_COLS;
                fwrite(line + e->left_col, 1, n, stdout);
            }
        }
        else{
            printf("~");
        }
    }
    
    //status bar
    move_cursor(rows+1,1);
    switch(e->mode){
        case 0: //normal
            print_status_line(e, "NORMAL");
            break;
        case 1: //insert
            print_status_line(e, "INSERT");
            break;
        case 2: //command
           {int len = clamp_int(e->cmd_len, 0, (int)sizeof(e->cmd) - 1);
            int max_cmd = (DISPLAY_COLS > 2) ? (DISPLAY_COLS - 2) : 0;
            if (len > max_cmd) len = max_cmd;
            printf(":%.*s", len, e->cmd);
            break;}
        default:
            break;
    }

    //if the user wants to move the cursor accross the screen
    //we keep cur_<r/c> within the range [0, rows-1]
    int cur_r = clamp_int(e->row - e->top_row, 0, rows > 0 ? rows - 1 : 0);
    int cur_c = clamp_int(e->col - e->left_col, 0, DISPLAY_COLS > 0 ? DISPLAY_COLS - 1 : 0);
    move_cursor(cur_r + 1, cur_c + 1);
    fflush(stdout);
}
