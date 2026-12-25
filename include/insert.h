#ifndef Insert_H
#define Insert_H
#include "editor.h"

void insert_handle_key(Editor*e ,int key); //each key has a case and deal diffrently gets one key, the switch picks its case, and each case changes only 
                                        //the parts of the editor it needs: cursor, text, mode or message.



#endif