
#ifndef TEXT_EDITOR_H
#define TEXT_EDITOR_H

typedef struct Node
{
    char *line;
    struct Node *prev;
    struct Node *next;

} Node;

typedef struct
{
    Node *head;
    Node *tail;
    Node *cursor;

    int cursorLine;
    int cursorPos;

} TextEditor;

void initializeEditor(TextEditor *editor);
void displayText(TextEditor *editor);
void freeEditor(TextEditor *editor);

#endif
