#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    int size;
    int count;
    int capacity;
    char ***boards;
    int *columnSizes;
    char **board;
    int *columns;
} SearchState;

static bool isSafe(const SearchState *state, int row, int column)
{
    for (int previous = 0; previous < row; previous++)
    {
        int previousColumn = state->columns[previous];
        if (previousColumn == column || abs(previousColumn - column) == row - previous)
        {
            return false;
        }
    }
    return true;
}

static void saveBoard(SearchState *state)
{
    if (state->count == state->capacity)
    {
        state->capacity = state->capacity == 0 ? 4 : state->capacity * 2;
        state->boards = realloc(state->boards, (size_t)state->capacity * sizeof(char **));
        state->columnSizes = realloc(state->columnSizes, (size_t)state->capacity * sizeof(int));
    }
    char **copy = malloc((size_t)state->size * sizeof(char *));
    for (int row = 0; row < state->size; row++)
    {
        copy[row] = malloc((size_t)state->size + 1);
        memcpy(copy[row], state->board[row], (size_t)state->size + 1);
    }
    state->boards[state->count] = copy;
    state->columnSizes[state->count] = state->size;
    state->count++;
}

static void placeQueen(SearchState *state, int row)
{
    if (row == state->size)
    {
        saveBoard(state);
        return;
    }
    for (int column = 0; column < state->size; column++)
    {
        if (isSafe(state, row, column))
        {
            state->columns[row] = column;
            state->board[row][column] = 'Q';
            placeQueen(state, row + 1);
            state->board[row][column] = '.';
        }
    }
}

char ***solveNQueens(int size, int *returnSize, int **returnColumnSizes)
{
    SearchState state = {size, 0, 0, NULL, NULL, NULL, NULL};
    state.board = malloc((size_t)size * sizeof(char *));
    state.columns = malloc((size_t)size * sizeof(int));
    for (int row = 0; row < size; row++)
    {
        state.board[row] = malloc((size_t)size + 1);
        memset(state.board[row], '.', (size_t)size);
        state.board[row][size] = '\0';
    }
    placeQueen(&state, 0);
    free(state.board);
    free(state.columns);
    *returnSize = state.count;
    *returnColumnSizes = state.columnSizes;
    return state.boards;
}
