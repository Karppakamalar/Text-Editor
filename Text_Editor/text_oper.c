
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "text_oper.h"

static char *clipboard = NULL;

// Insert text at the current cursor position
void insertText(TextEditor *editor, const char *text)
{
    int len;
    int text_len;
    char *temp;

    if (editor->cursor == NULL || text == NULL)
    {
        return;
    }

    len = strlen(editor->cursor->line);
    text_len = strlen(text);

    temp = realloc(editor->cursor->line, len + text_len + 1);

    if (temp == NULL)
    {
        return;
    }

    editor->cursor->line = temp;

    memmove(editor->cursor->line + editor->cursorPos + text_len,
            editor->cursor->line + editor->cursorPos,
            len - editor->cursorPos + 1);

    memcpy(editor->cursor->line + editor->cursorPos,
           text, text_len);

    editor->cursorPos += text_len;
}

// Delete characters from the cursor position
void deleteCharacters(TextEditor *editor, int num_chars)
{
    int len;
    int available;

    if (editor->cursor == NULL || num_chars <= 0)
    {
        return;
    }

    len = strlen(editor->cursor->line);
    available = len - editor->cursorPos;

    if (num_chars > available)
    {
        num_chars = available;
    }

    if (num_chars <= 0)
    {
        return;
    }

    memmove(editor->cursor->line + editor->cursorPos,
            editor->cursor->line + editor->cursorPos + num_chars,
            len - editor->cursorPos - num_chars + 1);
}

// Delete the current line
void deleteLine(TextEditor *editor)
{
    Node *temp;

    if (editor->cursor == NULL)
    {
        return;
    }

    temp = editor->cursor;

    // Keep at least one empty line
    if (editor->head == editor->tail)
    {
        editor->cursor->line[0] = '\0';
        editor->cursorPos = 0;
        return;
    }

    if (temp->prev != NULL)
    {
        temp->prev->next = temp->next;
    }
    else
    {
        editor->head = temp->next;
    }

    if (temp->next != NULL)
    {
        temp->next->prev = temp->prev;
    }
    else
    {
        editor->tail = temp->prev;
    }

    if (temp->prev != NULL)
    {
        editor->cursor = temp->prev;
        editor->cursorLine--;
    }
    else
    {
        editor->cursor = temp->next;
    }

    editor->cursorPos = 0;

    free(temp->line);
    free(temp);
}

// Copy characters from cursor position
void copyText(TextEditor *editor, int num_chars)
{
    int len;
    int available;

    if (editor->cursor == NULL || num_chars <= 0)
    {
        return;
    }

    len = strlen(editor->cursor->line);
    available = len - editor->cursorPos;

    if (num_chars > available)
    {
        num_chars = available;
    }

    if (num_chars <= 0)
    {
        return;
    }

    free(clipboard);

    clipboard = malloc(num_chars + 1);

    if (clipboard == NULL)
    {
        return;
    }

    strncpy(clipboard,
            editor->cursor->line + editor->cursorPos,
            num_chars);

    clipboard[num_chars] = '\0';
}

// Cut characters from cursor position
void cutText(TextEditor *editor, int num_chars)
{
    copyText(editor, num_chars);
    deleteCharacters(editor, num_chars);
}

// Paste copied text at cursor position
void pasteText(TextEditor *editor)
{
    if (clipboard != NULL)
    {
        insertText(editor, clipboard);
    }
}

// Split the current line at the cursor position
void splitLine(TextEditor *editor)
{
    Node *new_node;
    char *remaining_text;
    int len;

    if (editor->cursor == NULL)
    {
        return;
    }

    len = strlen(editor->cursor->line);

    // Store the text after the cursor
    remaining_text = malloc(len - editor->cursorPos + 1);

    if (remaining_text == NULL)
    {
        return;
    }

    strcpy(remaining_text,
           editor->cursor->line + editor->cursorPos);

    // Create a new node
    new_node = malloc(sizeof(Node));

    if (new_node == NULL)
    {
        free(remaining_text);
        return;
    }

    new_node->line = remaining_text;
    new_node->prev = editor->cursor;
    new_node->next = editor->cursor->next;

    // Connect the new node
    if (editor->cursor->next != NULL)
    {
        editor->cursor->next->prev = new_node;
    }
    else
    {
        editor->tail = new_node;
    }

    editor->cursor->next = new_node;

    // Terminate the current line at cursor position
    editor->cursor->line[editor->cursorPos] = '\0';

    // Move cursor to the new line
    editor->cursor = new_node;
    editor->cursorLine++;
    editor->cursorPos = 0;
}
