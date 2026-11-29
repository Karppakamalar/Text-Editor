#ifndef FILE_OPER_H
#define FILE_OPER_H

#include "text_editor.h"

int openFile(TextEditor *editor, const char *filename);
int saveFile(TextEditor *editor, const char *filename);
void closeFile(TextEditor *editor);

#endif
