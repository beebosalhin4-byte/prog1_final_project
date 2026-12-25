#include "vim_io.h"
#include "display.h"
#include "editor.h"
#include "util.h"
#include"command.h"
#include"fileio.h"
#include "undo.h"
#include "normal.h"
#include "insert.h"
#include "buffer.h"
#include<limits.h>
#include<math.h>
#include<stdlib.h>
#include<stdio.h>
#include<string.h>



int main(int argc, char **argv){
    if (argc < 2 ){ printf("usage : no file to load ");  return -1;}

    else { char text[245]; Editor *e, ed ; e=&ed; editor_init(e, argv[1]);
    if(file_load(argv[1], &(e->buf), text , 245)==-1) {editor_free(e); return -1;} 

    else{

    while(e->quit !=1)
    {
    display_scroll_to_cursor(e);
    display_draw(e);
    int key= read_key();
    if(e-> mode == MODE_NORMAL) normal_handle_key(e , key);
    if(e-> mode == MODE_INSERT) insert_handle_key(e ,key);
    if(e-> mode == MODE_COMMAND) command_handle_key(e ,key);
    }
    editor_free(e);
    return 0;
    }
    }

    return 0;
}
