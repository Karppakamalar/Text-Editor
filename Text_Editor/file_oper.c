#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "file_oper.h"

// Add a new line to the editor
static int appendLine(TextEditor *editor, const char *line)
{
    Node *new_node;

    new_node = malloc(sizeof(Node));

    if (new_node == NULL)
    {
        return 0;
    }

    new_node->line = malloc(strlen(line) + 1);

    if (new_node->line == NULL)
    {
        free(new_node);
        return 0;
    }

    strcpy(new_node->line, line);

    new_node->prev = editor->tail;
    new_node->next = NULL;

    if (editor->tail != NULL)
    {
        editor->tail->next = new_node;
    }
    else
    {
        editor->head = new_node;
    }

    editor->tail = new_node;

    return 1;
}

// Open and read a file
int openFile(TextEditor *editor, const char *filename)
{
    FILE *fp;
    TextEditor temp;
    char *line;
    char *new_line;
    int ch;
    int len = 0;
    int success = 1;

    fp = fopen(filename, "r");

    if (fp == NULL)
    {
        printf("Unable to open file\n");
        return 0;
    }

    temp.head = NULL;
    temp.tail = NULL;
    temp.cursor = NULL;
    temp.cursorLine = 1;
    temp.cursorPos = 0;

    line = malloc(1);

    if (line == NULL)
    {
        fclose(fp);
        return 0;
    }

    line[0] = '\0';

    while ((ch = fgetc(fp)) != EOF)
    {
        if (ch == '\n')
        {
            // Remove carriage return from Windows line endings
            if (len > 0 && line[len - 1] == '\r')
            {
                len--;
            }

            line[len] = '\0';

            if (!appendLine(&temp, line))
            {
                success = 0;
                break;
            }

            len = 0;
            line[0] = '\0';
        }
        else
        {
            new_line = realloc(line, len + 2);

            if (new_line == NULL)
            {
                success = 0;
                break;
            }

            line = new_line;

            line[len++] = (char)ch;
            line[len] = '\0';
        }
    }

    if (success && ferror(fp))
    {
        success = 0;
    }

    // Append the final line if it contains text
    if (success && len > 0)
    {
        if (line[len - 1] == '\r')
        {
            line[--len] = '\0';
        }

        success = appendLine(&temp, line);
    }

    // Empty files should still contain one empty line
    if (success && temp.head == NULL)
    {
        success = appendLine(&temp, "");
    }

    free(line);
    fclose(fp);

    if (!success)
    {
        Node *current = temp.head;

        while (current != NULL)
        {
            Node *next = current->next;
            free(current->line);
            free(current);
            current = next;
        }

        printf("Memory or file reading error\n");
        return 0;
    }

    // Replace existing editor contents
    freeEditor(editor);

    *editor = temp;
    editor->cursor = editor->head;
    editor->cursorLine = 1;
    editor->cursorPos = 0;

    printf("File opened successfully\n");

    return 1;
}

// Save editor contents into a file
int saveFile(TextEditor *editor, const char *filename)
{
    FILE *fp;
    Node *temp;

    fp = fopen(filename, "w");

    if (fp == NULL)
    {
        printf("Unable to save file\n");
        return 0;
    }

    temp = editor->head;

    while (temp != NULL)
    {
        if (fputs(temp->line, fp) == EOF)
        {
            fclose(fp);
            printf("Error while saving file\n");
            return 0;
        }

        if (temp->next != NULL && fputc('\n', fp) == EOF)
        {
            fclose(fp);
            printf("Error while saving file\n");
            return 0;
        }

        temp = temp->next;
    }

    if (fclose(fp) == EOF)
    {
        printf("Error while closing file\n");
        return 0;
    }

    printf("File saved successfully\n");

    return 1;
}

// Close file and clear editor contents
void closeFile(TextEditor *editor)
{
    freeEditor(editor);
    initializeEditor(editor);

    printf("File closed successfully\n");
}
