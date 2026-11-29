
#ifndef DISPLAY_SEARCH_H
#define DISPLAY_SEARCH_H

#include "text_editor.h"

void showCursorPosition(TextEditor *editor);
int findText(TextEditor *editor, const char *search);
int replaceText(TextEditor *editor, const char *old_text,const char *new_text);

#endif
