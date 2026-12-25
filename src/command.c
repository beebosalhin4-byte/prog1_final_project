#include"command.h"
#include"fileio.h"

#include<stdio.h>
#include<string.h>

#define Key_ESC 27
#define Key_CTRL_H 8
#define Key_DEL 127

static void leave_command_mode(Editor*e)
{
e->cmd_len = 0;
e->cmd[0] = '\0';
e->mode = MODE_NORMAL;
}

static int save(Editor*e)
{
char msg[128];
if(file_save(e->filename , &e->buf , msg , (int)sizeof msg) != 0) 
{
  editor_set_message(e , msg);
  return -1;
}
undo_mark_saved(&(e->undo));
e->modified = undo_is_modified(&(e->undo));
snprintf(msg , sizeof msg , "\"%.90s\" written" , e->filename);
editor_set_message(e , msg);
return 0;
}

static void run_command(Editor*e)
{
char msg[128];
if(strcmp(e->cmd , "w") == 0) 
  save(e);
else if(strcmp(e->cmd , "q") == 0) 
{
  if(e->modified) 
    editor_set_message(e , "E37: No write since last change (add ! to override)");
  else 
    e->quit = 1;
} 
else if(strcmp(e->cmd , "wq") == 0) 
{
  if(save(e) == 0)
    e->quit = 1;
} 
else if(strcmp(e->cmd , "q!") == 0)
  e->quit = 1;
else if (e->cmd[0] != '\0') 
{
  snprintf(msg , sizeof msg , "E492: Not an editor command: %s" , e->cmd);
  editor_set_message(e , msg);
}
}

void command_handle_key(Editor*e , int key)
{
if(key == '\r' || key == '\n') 
{
  e->cmd[e->cmd_len] = '\0';
  run_command(e);
  leave_command_mode(e);
} 
else if(key == Key_ESC) 
  leave_command_mode(e);
else if(key == Key_DEL || key == Key_CTRL_H) 
{
  if (e->cmd_len > 0) 
  {
    e->cmd_len--;
    e->cmd[e->cmd_len] = '\0';
  } 
  else 
    leave_command_mode(e);
} 
else if(key >= 32 && key <= 126 && e->cmd_len < (int)sizeof e->cmd - 1) 
{
  e->cmd[e->cmd_len] = (char)key;
  e->cmd_len++;
  e->cmd[e->cmd_len] = '\0';
}
}
