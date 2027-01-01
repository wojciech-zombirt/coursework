#include "tetris.h"
#include <stdlib.h>
#include <time.h>


const char pieces[PIECE_COUNT][ROTATION_COUNT][PIECE_SIZE][PIECE_SIZE] = {
    /* square */
    {
        {
            {1, 1, 0, 0},
            {1, 1, 0, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}
        },
        {
            {1, 1, 0, 0},
            {1, 1, 0, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}
        },
        {
            {1, 1, 0, 0},
            {1, 1, 0, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}
        },
        {
            {1, 1, 0, 0},
            {1, 1, 0, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}
        }
    },
    /* I */
    {
        {
            {1, 2, 1, 1},
            {0, 0, 0, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}
        },
        {
            {1, 0, 0, 0},
            {2, 0, 0, 0},
            {1, 0, 0, 0},
            {1, 0, 0, 0}
        },
        {
            {1, 1, 2, 1},
            {0, 0, 0, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}
        },
        {
            {1, 0, 0, 0},
            {1, 0, 0, 0},
            {2, 0, 0, 0},
            {1, 0, 0, 0}
        }
    },
    /* L */
    {
        {
            {1, 0, 0, 0},
            {2, 0, 0, 0},
            {1, 1, 0, 0},
            {0, 0, 0, 0}
        },
        {
            {1, 2, 1, 0},
            {1, 0, 0, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}
        },
        {
            {1, 1, 0, 0},
            {0, 2, 0, 0},
            {0, 1, 0, 0},
            {0, 0, 0, 0}
        },
        {
            {0, 0, 1, 0},
            {1, 2, 1, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}
        }
    },
    /* L mirrored */
    {
        {
            {0, 1, 0, 0},
            {0, 2, 0, 0},
            {1, 1, 0, 0},
            {0, 0, 0, 0}
        },
        {
            {1, 0, 0, 0},
            {1, 2, 1, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}
        },
        {
            {1, 1, 0, 0},
            {2, 0, 0, 0},
            {1, 0, 0, 0},
            {0, 0, 0, 0}
        },
        {
            {1, 2, 1, 0},
            {0, 0, 1, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}
        }
    },
    /* N */
    {
        {
            {0, 1, 0, 0},
            {2, 1, 0, 0},
            {1, 0, 0, 0},
            {0, 0, 0, 0}
        },
        {
            {1, 2, 0, 0},
            {0, 1, 1, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}
        },
        {
            {0, 1, 0, 0},
            {1, 2, 0, 0},
            {1, 0, 0, 0},
            {0, 0, 0, 0}
        },
        {
            {1, 1, 0, 0},
            {0, 2, 1, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}
        }
    },
    /* N mirrored */
    {
        {
            {1, 0, 0, 0},
            {2, 1, 0, 0},
            {0, 1, 0, 0},
            {0, 0, 0, 0}
        },
        {
            {0, 2, 1, 0},
            {1, 1, 0, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}
        },
        {
            {1, 0, 0, 0},
            {1, 2, 0, 0},
            {0, 1, 0, 0},
            {0, 0, 0, 0}
        },
        {
            {0, 1, 1, 0},
            {1, 2, 0, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}
        }
    },
    /* T */
    {
        {
            {1, 0, 0, 0},
            {2, 1, 0, 0},
            {1, 0, 0, 0},
            {0, 0, 0, 0}
        },
        {
            {1, 2, 1, 0},
            {0, 1, 0, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}
        },
        {
            {0, 1, 0, 0},
            {1, 2, 0, 0},
            {0, 1, 0, 0},
            {0, 0, 0, 0}
        },
        {
            {0, 1, 0, 0},
            {1, 2, 1, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}
        }
    }
};


static void findPivot(int kind, int rotation, int *pivotRow, int *pivotCol)
{
    int row;
    int col;

    for (row = FIRST_BLOCK; row < PIECE_SIZE; row++) {
        for (col = FIRST_BLOCK; col < PIECE_SIZE; col++) {
            if (pieces[kind][rotation][row][col] == PIVOT_CELL) {
                *pivotRow = row;
                *pivotCol = col;
                return;
            }
        }
    }

    *pivotRow = FIRST_BLOCK; //if doesnt find zero
    *pivotCol = FIRST_BLOCK;
}


void initPieceRandomizer(void)
{
    srand((unsigned int)time(NULL));
}

// Create a new piece at the top of the board.
void spawnPiece(ActivePiece *piece)
{
    piece->kind = rand() % PIECE_COUNT;
    piece->rotation = ROTATION_0;
    piece->x = SPAWN_X;
    piece->y = SPAWN_Y;
}


void getBlockPosition(
    int kind,
    int rotation,
    int pivotX,
    int pivotY,
    int row,
    int col,
    int *x,
    int *y)
{
    int pivotRow;
    int pivotCol;

    findPivot(kind, rotation, &pivotRow, &pivotCol);

    *x = pivotX + col - pivotCol;
    *y = pivotY + row - pivotRow;
}


bool movePiece(ActivePiece *piece, int dx, int dy)
{// cannot move when no space
    if (!checkCollision(piece, piece->x + dx, piece->y + dy, piece->rotation)) {
        piece->x += dx;
        piece->y += dy;
        return true;
    }

    return false;
}

//rotation without squere
void rotatePiece(ActivePiece *piece)
{
    int nextRotation;

    if (piece->kind == PIECE_SQUARE) {
        return;
    }

    nextRotation = (piece->rotation + ROTATION_90) % ROTATION_COUNT;

    if (!checkCollision(piece, piece->x, piece->y, nextRotation)) {
        piece->rotation = nextRotation;
    }
}
