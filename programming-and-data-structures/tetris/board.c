#include "tetris.h"

int board[BOARD_HEIGHT][BOARD_WIDTH];

void clearBoard(void)
{
    int row;
    int col;

    for (row = 0; row < BOARD_HEIGHT; row++) {
        for (col = 0; col < BOARD_WIDTH; col++) {
            board[row][col] = EMPTY_CELL;
        }
    }
}

bool checkCollision(const ActivePiece *piece, int x, int y, int rotation)
{
    int row;
    int col;
    int bx;
    int by;

    for (row = 0; row < PIECE_SIZE; row++) {
        for (col = 0; col < PIECE_SIZE; col++) {
            if (pieces[piece->kind][rotation][row][col] == EMPTY_CELL) {
                continue;
            }

            getBlockPosition(piece->kind, rotation, x, y, row, col, &bx, &by);

            if (bx < 0 || bx >= BOARD_WIDTH) {
                return true;
            }

            if (by >= BOARD_HEIGHT) {
                return true;
            }

            if (by >= 0 && board[by][bx] != EMPTY_CELL) {
                return true;
            }
        }
    }

    return false;
}

void lockPiece(const ActivePiece *piece)
{
    int row;
    int col;
    int bx;
    int by;

    for (row = 0; row < PIECE_SIZE; row++) {
        for (col = 0; col < PIECE_SIZE; col++) {
            if (pieces[piece->kind][piece->rotation][row][col] == EMPTY_CELL) {
                continue;
            }
static bool isRowFull(int row)
{
    int col;

    for (col = 0; col < BOARD_WIDTH; col++) {
        if (board[row][col] == EMPTY_CELL) {
            return false;
        }
    }

    return true;
}

static void removeRow(int targetRow)
{
    int row;
    int col;

    for (row = targetRow; row > 0; row--) {
        for (col = 0; col < BOARD_WIDTH; col++) {
            board[row][col] = board[row - 1][col];
        }
    }

    for (col = 0; col < BOARD_WIDTH; col++) {
        board[0][col] = EMPTY_CELL;
    }
}

int clearFullRows(void)
{
    int row;
    int cleared;

    row = BOARD_HEIGHT - 1;
    cleared = 0;

    while (row >= 0) {
        if (isRowFull(row)) {
            removeRow(row);
            cleared++;
        } else {
            row--;
        }
    }

    return cleared;
}
