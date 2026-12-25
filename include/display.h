#ifndef DISPLAY_ROWS
#define DISPLAY_ROWS 20
#endif

#ifndef DISPLAY_COLS
#define DISPLAY_COLS 80
#endif

#ifndef Display_H
#define Display_H

#include "editor.h"

void display_draw(const Editor *e);
void display_scroll_to_cursor(Editor *e);

#endif