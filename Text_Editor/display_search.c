
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "display_search.h"

// Display current cursor position
void showCursorPosition(TextEditor *editor)
{
    printf("Cursor Line: %d\n", editor->cursorLine);
    printf("Cursor Position: %d\n", editor->cursorPos);
}

// Search for text throughout the editor
int findText(TextEditor *editor, const char *search)
{
    Node *temp;
    char *position;
    int count = 0;
    int line_no = 1;
    int column;

    if (search == NULL || search[0] == '\0')
    {
        return 0;
    }

    temp = editor->head;

    while (temp != NULL)
    {
        position = temp->line;

        while ((position = strstr(position, search)) != NULL)
        {
            column = position - temp->line;

            printf("Found at Line %d, Column %d\n",
                   line_no, column);

            count++;

            position++;
        }

        temp = temp->next;
        line_no++;
    }

    printf("Total matches found: %d\n", count);

    return count;
}

// Replace all occurrences of old text with new text
int replaceText(TextEditor *editor, const char *old_text,
                const char *new_text)
{
    Node *temp;
    char *position;
    char *new_line;
    char *src;
    char *dest;

    size_t old_len;
    size_t new_len;
    size_t count;
    size_t new_size;

    int total = 0;

    if (old_text == NULL || new_text == NULL ||
        old_text[0] == '\0')
    {
        return 0;
    }

    old_len = strlen(old_text);
    new_len = strlen(new_text);

    temp = editor->head;

    while (temp != NULL)
    {
        count = 0;
        position = temp->line;

        // Count matches in current line
        while ((position = strstr(position, old_text)) != NULL)
        {
            count++;
            position += old_len;
        }

        if (count > 0)
        {
            // Calculate required memory
            new_size = strlen(temp->line) +
                       count * (new_len - old_len) + 1;

            // Handle shorter replacement strings safely
            if (new_len < old_len)
            {
                new_size = strlen(temp->line) -
                           count * (old_len - new_len) + 1;
            }

            new_line = malloc(new_size);

            if (new_line == NULL)
            {
                return total;
            }

            src = temp->line;
            dest = new_line;

            while ((position = strstr(src, old_text)) != NULL)
            {
                size_t prefix_len = position - src;

                memcpy(dest, src, prefix_len);
                dest += prefix_len;

                memcpy(dest, new_text, new_len);
                dest += new_len;

                src = position + old_len;
            }

            strcpy(dest, src);

            free(temp->line);
            temp->line = new_line;

            total += count;
        }

        temp = temp->next;
    }

    printf("Total replacements: %d\n", total);

    return total;
}
