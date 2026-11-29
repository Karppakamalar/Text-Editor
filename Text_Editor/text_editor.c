
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "text_editor.h"
#include "text_oper.h"
#include "curser_navigations.h"
#include "file_oper.h"
#include "display_search.h"
#include "undo_redo.h"

// Initialize the editor with one empty line
void initializeEditor(TextEditor *editor)
{
    Node *new_node;

    new_node = malloc(sizeof(Node));

    if (new_node == NULL)
    {
        printf("Memory allocation failed\n");
        exit(1);
    }

    new_node->line = malloc(1);

    if (new_node->line == NULL)
    {
        free(new_node);
        printf("Memory allocation failed\n");
        exit(1);
    }

    new_node->line[0] = '\0';

    new_node->prev = NULL;
    new_node->next = NULL;

    editor->head = new_node;
    editor->tail = new_node;
    editor->cursor = new_node;

    editor->cursorLine = 1;
    editor->cursorPos = 0;
}

// Display all lines
void displayText(TextEditor *editor)
{
    Node *temp;
    int line_no = 1;

    temp = editor->head;

    printf("\n------ TEXT EDITOR ------\n");

    while (temp != NULL)
    {
        printf("%d: %s\n", line_no, temp->line);

        temp = temp->next;
        line_no++;
    }

    printf("\nCursor Line: %d", editor->cursorLine);
    printf("\nCursor Position: %d\n", editor->cursorPos);
}

// Free allocated memory
void freeEditor(TextEditor *editor)
{
    Node *temp;

    temp = editor->head;

    while (temp != NULL)
    {
        Node *next = temp->next;

        free(temp->line);
        free(temp);

        temp = next;
    }

    editor->head = NULL;
    editor->tail = NULL;
    editor->cursor = NULL;
}

// Main function
int main(void)
{
    HistoryStack undoStack;
    HistoryStack redoStack;
    TextEditor editor;
    char command[500];
    int num;

    initializeEditor(&editor);
    initializeHistory(&undoStack);
    initializeHistory(&redoStack);

    while (1)
    {
        printf("\nEnter command: ");

        if (fgets(command, sizeof(command), stdin) == NULL)
        {
            break;
        }

        command[strcspn(command, "\n")] = '\0';

        if (strncmp(command, "insert ", 7) == 0)
        {
            saveState(&undoStack, &editor);
            clearHistory(&redoStack);

            insertText(&editor, command + 7);
            printf("Text inserted successfully\n");
        }
        else if (strncmp(command, "delete ", 7) == 0)
        {
            saveState(&undoStack, &editor);
            clearHistory(&redoStack);

            num = atoi(command + 7);
            deleteCharacters(&editor, num);
            printf("Characters deleted\n");
        }
        else if (strncmp(command, "copy ", 5) == 0)
        {
            num = atoi(command + 5);
            copyText(&editor, num);
            printf("Text copied\n");
        }
        else if (strncmp(command, "cut ", 4) == 0)
        {
            saveState(&undoStack, &editor);
            clearHistory(&redoStack);

            num = atoi(command + 4);
            cutText(&editor, num);
            printf("Text cut\n");
        }
        else if (strcmp(command, "paste") == 0)
        {
            saveState(&undoStack, &editor);
            clearHistory(&redoStack);

            pasteText(&editor);
            printf("Text pasted\n");
        }
        else if (strcmp(command, "delete_line") == 0)
        {
            saveState(&undoStack, &editor);
            clearHistory(&redoStack);

            deleteLine(&editor);
            printf("Line deleted\n");
        }
        else if (strcmp(command, "print") == 0)
        {
            displayText(&editor);
        }
        else if (strcmp(command, "exit") == 0)
        {
            break;
        }
        else if (strcmp(command, "left") == 0)
        {
            moveCursorLeft(&editor);
        }
        else if (strcmp(command, "right") == 0)
        {
            moveCursorRight(&editor);
        }
        else if (strcmp(command, "up") == 0)
        {
            moveCursorUp(&editor);
        }
        else if (strcmp(command, "down") == 0)
        {
            moveCursorDown(&editor);
        }
        else if (strcmp(command, "newline") == 0)
        {
            saveState(&undoStack, &editor);
            clearHistory(&redoStack);

            splitLine(&editor);
            printf("New line created\n");
        }
        else if (strcmp(command, "home") == 0)
        {
            jumpToStartOfLine(&editor);
        }
        else if (strcmp(command, "end") == 0)
        {
            jumpToEndOfLine(&editor);
        }
        else if (strcmp(command, "file_start") == 0)
        {
            jumpToStartOfFile(&editor);
        }
        else if (strcmp(command, "file_end") == 0)
        {
            jumpToEndOfFile(&editor);
        }
        else if (strncmp(command, "open ", 5) == 0)
        {
            if (openFile(&editor, command + 5))
            {
                clearHistory(&undoStack);
                clearHistory(&redoStack);
            }
        }
        else if (strncmp(command, "save ", 5) == 0)
        {
            saveFile(&editor, command + 5);
        }
        else if (strcmp(command, "close") == 0)
        {
            clearHistory(&undoStack);
            clearHistory(&redoStack);

            closeFile(&editor);
        }
        else if (strcmp(command, "position") == 0)
        {
            showCursorPosition(&editor);
        }
        else if (strncmp(command, "find ", 5) == 0)
        {
            findText(&editor, command + 5);
        }
        else if (strncmp(command, "replace ", 8) == 0)
        {
            char old_text[100];
            char new_text[100];

            if (sscanf(command + 8, "%99s %99s",old_text, new_text) == 2)
            {
                saveState(&undoStack, &editor);
                clearHistory(&redoStack);
                replaceText(&editor, old_text, new_text);
            }
            else
            {
                printf("Usage: replace old_text new_text\n");
            }
        }
        else if (strcmp(command, "undo") == 0)
        {
            undo(&editor, &undoStack, &redoStack);
        }
        else if (strcmp(command, "redo") == 0)
        {
            redo(&editor, &undoStack, &redoStack);
        }
        else
        {
            printf("Invalid command\n");
        }
    }

    clearHistory(&undoStack);
    clearHistory(&redoStack); 
    freeEditor(&editor);

    return 0;
}
