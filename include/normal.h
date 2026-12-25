#ifndef Normal_H
#define Normal_H
#include "editor.h"

void normal_handle_key(Editor*e ,int key); //each key has a case and deal diffrently gets one key, the switch picks its case, and each case changes only 
                                        //the parts of the editor it needs: cursor, text, mode or message.
                                        //Keys that do the same thing with a small difference can
                                        //  share code, and any unknown key does nothing.



#endif