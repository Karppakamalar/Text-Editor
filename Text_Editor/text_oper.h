
#ifndef TEXT_OPER_H
#define TEXT_OPER_H

#include "text_editor.h"

void insertText(TextEditor *editor, const char *text);
void deleteCharacters(TextEditor *editor, int num_chars);
void deleteLine(TextEditor *editor);

void copyText(TextEditor *editor, int num_chars);
void cutText(TextEditor *editor, int num_chars);
void pasteText(TextEditor *editor);

void splitLine(TextEditor *editor);

#endif
