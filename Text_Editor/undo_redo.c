
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "undo_redo.h"

// Free memory allocated for a history state
static void freeState(HistoryState *state)
{
    int i;

    for (i = 0; i < state->lineCount; i++)
    {
        free(state->lines[i]);
    }

    free(state->lines);
}

// Initialize history stack
void initializeHistory(HistoryStack *stack)
{
    stack->states = NULL;
    stack->size = 0;
    stack->capacity = 0;
}

// Clear all history
void clearHistory(HistoryStack *stack)
{
    int i;

    for (i = 0; i < stack->size; i++)
    {
        freeState(&stack->states[i]);
    }

    free(stack->states);

    stack->states = NULL;
    stack->size = 0;
    stack->capacity = 0;
}

// Save current editor state
int saveState(HistoryStack *stack, TextEditor *editor)
{
    HistoryState state;
    Node *temp;
    int i = 0;

    state.lineCount = 0;
    state.cursorLine = editor->cursorLine;
    state.cursorPos = editor->cursorPos;

    temp = editor->head;

    while (temp != NULL)
    {
        state.lineCount++;
        temp = temp->next;
    }

    state.lines = malloc(state.lineCount * sizeof(char *));

    if (state.lines == NULL)
    {
        return 0;
    }

    temp = editor->head;

    while (temp != NULL)
    {
        state.lines[i] = malloc(strlen(temp->line) + 1);

        if (state.lines[i] == NULL)
        {
            state.lineCount = i;
            freeState(&state);
            return 0;
        }

        strcpy(state.lines[i], temp->line);

        i++;
        temp = temp->next;
    }

    // Increase stack capacity when required
    if (stack->size == stack->capacity)
    {
        int new_capacity;
        HistoryState *new_states;

        new_capacity = (stack->capacity == 0) ?
                       2 : stack->capacity * 2;

        new_states = realloc(stack->states,
                             new_capacity * sizeof(HistoryState));

        if (new_states == NULL)
        {
            freeState(&state);
            return 0;
        }

        stack->states = new_states;
        stack->capacity = new_capacity;
    }

    stack->states[stack->size] = state;
    stack->size++;

    return 1;
}

// Restore editor from a saved state
static int restoreState(TextEditor *editor, HistoryState *state)
{
    TextEditor temp;
    Node *new_node;
    int i;

    temp.head = NULL;
    temp.tail = NULL;
    temp.cursor = NULL;
    temp.cursorLine = 1;
    temp.cursorPos = 0;

    for (i = 0; i < state->lineCount; i++)
    {
        new_node = malloc(sizeof(Node));

        if (new_node == NULL)
        {
            Node *current = temp.head;

            while (current != NULL)
            {
                Node *next = current->next;
                free(current->line);
                free(current);
                current = next;
            }

            return 0;
        }

        new_node->line = malloc(strlen(state->lines[i]) + 1);

        if (new_node->line == NULL)
        {
            free(new_node);

            Node *current = temp.head;

            while (current != NULL)
            {
                Node *next = current->next;
                free(current->line);
                free(current);
                current = next;
            }

            return 0;
        }

        strcpy(new_node->line, state->lines[i]);

        new_node->prev = temp.tail;
        new_node->next = NULL;

        if (temp.tail != NULL)
        {
            temp.tail->next = new_node;
        }
        else
        {
            temp.head = new_node;
        }

        temp.tail = new_node;
    }

    // Ensure at least one empty line exists
    if (temp.head == NULL)
    {
        new_node = malloc(sizeof(Node));

        if (new_node == NULL)
        {
            return 0;
        }

        new_node->line = malloc(1);

        if (new_node->line == NULL)
        {
            free(new_node);
            return 0;
        }

        new_node->line[0] = '\0';
        new_node->prev = NULL;
        new_node->next = NULL;

        temp.head = new_node;
        temp.tail = new_node;
    }

    temp.cursorLine = state->cursorLine;

    if (temp.cursorLine < 1)
    {
        temp.cursorLine = 1;
    }

    temp.cursor = temp.head;

    for (i = 1; i < temp.cursorLine && temp.cursor->next != NULL; i++)
    {
        temp.cursor = temp.cursor->next;
    }

    temp.cursorLine = i;

    temp.cursorPos = state->cursorPos;

    if (temp.cursorPos < 0)
    {
        temp.cursorPos = 0;
    }

    if (temp.cursorPos > (int)strlen(temp.cursor->line))
    {
        temp.cursorPos = strlen(temp.cursor->line);
    }

    freeEditor(editor);
    *editor = temp;

    return 1;
}

// Undo the last operation
int undo(TextEditor *editor, HistoryStack *undoStack,HistoryStack *redoStack)
{
    HistoryState state;

    if (undoStack->size == 0)
    {
        printf("Nothing to undo\n");
        return 0;
    }

    if (!saveState(redoStack, editor))
    {
        printf("Unable to save redo state\n");
        return 0;
    }

    state = undoStack->states[undoStack->size - 1];

    if (!restoreState(editor, &state))
    {
        freeState(&redoStack->states[--redoStack->size]);
        printf("Unable to restore previous state\n");
        return 0;
    }

    freeState(&state);
    undoStack->size--;

    printf("Undo successful\n");

    return 1;
}

// Redo the previously undone operation
int redo(TextEditor *editor, HistoryStack *undoStack,HistoryStack *redoStack)
{
    HistoryState state;

    if (redoStack->size == 0)
    {
        printf("Nothing to redo\n");
        return 0;
    }

    if (!saveState(undoStack, editor))
    {
        printf("Unable to save undo state\n");
        return 0;
    }

    state = redoStack->states[redoStack->size - 1];

    if (!restoreState(editor, &state))
    {
        freeState(&undoStack->states[--undoStack->size]);
        printf("Unable to restore next state\n");
        return 0;
    }

    freeState(&state);
    redoStack->size--;

    printf("Redo successful\n");

    return 1;
}
