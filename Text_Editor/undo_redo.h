
#ifndef UNDO_REDO_H
#define UNDO_REDO_H

#include "text_editor.h"

typedef struct
{
    char **lines;
    int lineCount;
    int cursorLine;
    int cursorPos;

} HistoryState;

typedef struct
{
    HistoryState *states;
    int size;
    int capacity;

} HistoryStack;

void initializeHistory(HistoryStack *stack);
void clearHistory(HistoryStack *stack);

int saveState(HistoryStack *stack, TextEditor *editor);

int undo(TextEditor *editor, HistoryStack *undoStack,HistoryStack *redoStack);

int redo(TextEditor *editor, HistoryStack *undoStack,HistoryStack *redoStack);

#endif
