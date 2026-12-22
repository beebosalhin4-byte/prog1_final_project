#ifndef DISPLAY_H
#define DISPLAY_H

#include <stddef.h>
#include "vim_io.h"
#include "editor.h"

void display_draw(const Editor *e);
void display_scroll2cursor(Editor *e);


#endif