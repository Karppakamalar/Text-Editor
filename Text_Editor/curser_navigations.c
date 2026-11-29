
#include <string.h>
#include "curser_navigations.h"

// Move cursor one position left
void moveCursorLeft(TextEditor *editor)
{
    if (editor->cursor == NULL)
    {
        return;
    }

    if (editor->cursorPos > 0)
    {
        editor->cursorPos--;
    }
    else if (editor->cursor->prev != NULL)
    {
        editor->cursor = editor->cursor->prev;
        editor->cursorLine--;

        editor->cursorPos = strlen(editor->cursor->line);
    }
}

// Move cursor one position right
void moveCursorRight(TextEditor *editor)
{
    int len;

    if (editor->cursor == NULL)
    {
        return;
    }

    len = strlen(editor->cursor->line);

    if (editor->cursorPos < len)
    {
        editor->cursorPos++;
    }
    else if (editor->cursor->next != NULL)
    {
        editor->cursor = editor->cursor->next;
        editor->cursorLine++;

        editor->cursorPos = 0;
    }
}

// Move cursor one line up
void moveCursorUp(TextEditor *editor)
{
    int len;

    if (editor->cursor == NULL || editor->cursor->prev == NULL)
    {
        return;
    }

    editor->cursor = editor->cursor->prev;
    editor->cursorLine--;

    len = strlen(editor->cursor->line);

    if (editor->cursorPos > len)
    {
        editor->cursorPos = len;
    }
}

// Move cursor one line down
void moveCursorDown(TextEditor *editor)
{
    int len;

    if (editor->cursor == NULL || editor->cursor->next == NULL)
    {
        return;
    }

    editor->cursor = editor->cursor->next;
    editor->cursorLine++;

    len = strlen(editor->cursor->line);

    if (editor->cursorPos > len)
    {
        editor->cursorPos = len;
    }
}

// Move cursor to the beginning of current line
void jumpToStartOfLine(TextEditor *editor)
{
    editor->cursorPos = 0;
}

// Move cursor to the end of current line
void jumpToEndOfLine(TextEditor *editor)
{
    if (editor->cursor != NULL)
    {
        editor->cursorPos = strlen(editor->cursor->line);
    }
}

// Move cursor to the beginning of file
void jumpToStartOfFile(TextEditor *editor)
{
    if (editor->head != NULL)
    {
        editor->cursor = editor->head;
        editor->cursorLine = 1;
        editor->cursorPos = 0;
    }
}

// Move cursor to the end of file
void jumpToEndOfFile(TextEditor *editor)
{
    if (editor->tail != NULL)
    {
        editor->cursor = editor->tail;
        editor->cursorLine = 1;

        Node *temp = editor->head;

        while (temp != editor->tail)
        {
            editor->cursorLine++;
            temp = temp->next;
        }

        editor->cursorPos = strlen(editor->cursor->line);
    }
}