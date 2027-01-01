#include "primlib.h"
#include "tetris.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define BOARD_X ((gfx_screenWidth() - BOARD_WIDTH * CELL_SIZE) / CENTER_DIVISION)
#define BOARD_Y ((gfx_screenHeight() - BOARD_HEIGHT * CELL_SIZE) / CENTER_DIVISION)



static void drawCell(int col, int row, int cell)
{
    int x1 = BOARD_X + col * CELL_SIZE;
    int y1 = BOARD_Y + row * CELL_SIZE;
    int x2 = x1 + CELL_SIZE - 1;
    int y2 = y1 + CELL_SIZE - 1;

    if (cell == EMPTY_CELL) {
        gfx_rect(x1, y1, x2, y2, WHITE);

    } else if (cell == PIVOT_CELL) {
        gfx_filledRect(x1, y1, x2, y2, YELLOW);
        gfx_rect(x1, y1, x2, y2, BLACK);
    } else if (cell == 3) {
        gfx_filledRect(x1, y1, x2, y2, RED);   // Locked blocks turn red
        gfx_rect(x1, y1, x2, y2, BLACK);
    } else {
        gfx_filledRect(x1, y1, x2, y2, GREEN);
        gfx_rect(x1, y1, x2, y2, BLACK);
    }
}


static void drawBoard(void)
{
    int row;
    int col;

    for (row = FIRST_BLOCK; row < BOARD_HEIGHT; row++) {
        for (col = FIRST_BLOCK; col < BOARD_WIDTH; col++) {
            drawCell(col, row, board[row][col]);
        }
    }
}

//draw falling piece on top of the board
static void drawPiece(const ActivePiece *piece)
{
    int row;
    int col;
    int bx;
    int by;
    int block;

    for (row = FIRST_BLOCK; row < PIECE_SIZE; row++) {
        for (col = FIRST_BLOCK; col < PIECE_SIZE; col++) {
            block = pieces[piece->kind][piece->rotation][row][col];

            if (block == EMPTY_CELL) {
                continue;
            }

            getBlockPosition(piece->kind,
                             piece->rotation,
                             piece->x,
                             piece->y,
                             row,
                             col,
                             &bx,
                             &by);

            if (bx >= FIRST_BLOCK && bx < BOARD_WIDTH &&
                by >= FIRST_BLOCK && by < BOARD_HEIGHT) {
                drawCell(bx, by, block);
            }
        }
    }
}

//score
static void drawScore(int score)
{
    char text[TEXT_SIZE_LIMIT];

    snprintf(text, sizeof(text), "SCORE: %d", score);
    gfx_textout(BOARD_X + BOARD_WIDTH * CELL_SIZE + SCORE_SPACE_X,
                BOARD_Y + SCORE_SPACE_Y,
                text,
                WHITE);
}

//loss text
static void drawGameOver(void)
{
    int x1;
    int y1;
    int x2;
    int y2;
    int msgX;
    int msgY;
    int hintX;
    int hintY;
    char message[] = "GAME OVER";
    char hint[] = "ENTER or ESC";

    x1 = BOARD_X + (BOARD_WIDTH * CELL_SIZE - GAME_OVER_BOX_WIDTH) /
         CENTER_DIVISION;
    y1 = BOARD_Y + (BOARD_HEIGHT * CELL_SIZE - GAME_OVER_BOX_HEIGHT) /
         CENTER_DIVISION;
    x2 = x1 + GAME_OVER_BOX_WIDTH;
    y2 = y1 + GAME_OVER_BOX_HEIGHT;

    msgX = x1 + (GAME_OVER_BOX_WIDTH -
                  (int)(sizeof(message) - LENGTH_STRING) *
                  TEXT_CHAR_WIDTH) / CENTER_DIVISION;
    msgY = y1 + (GAME_OVER_BOX_HEIGHT -
                  (TWO_LINES * TEXT_CHAR_HEIGHT + TEXT_LINE_GAP)) /
                  CENTER_DIVISION;
    hintX = x1 + (GAME_OVER_BOX_WIDTH -
                   (int)(sizeof(hint) - LENGTH_STRING) *
                   TEXT_CHAR_WIDTH) / CENTER_DIVISION;
    hintY = msgY + TEXT_CHAR_HEIGHT + TEXT_LINE_GAP;

    gfx_filledRect(x1, y1, x2, y2, BLACK);
    gfx_rect(x1, y1, x2, y2, WHITE);
    gfx_textout(msgX, msgY, message, WHITE);
    gfx_textout(hintX, hintY, hint, WHITE);
}

//left right movement
static void handleHorizontalMovement(ActivePiece *piece, int *repeatDelay)
{
    bool left;
    bool right;

    left = gfx_isKeyDown(SDLK_LEFT);
    right = gfx_isKeyDown(SDLK_RIGHT);

    if (!left && !right) {
        *repeatDelay = FIRST_BLOCK;
        return;
    }

    if (*repeatDelay > FIRST_BLOCK) {
        (*repeatDelay)--;
        return;
    }

    if (left && !right) {
        movePiece(piece, MOVE_LEFT, FIRST_BLOCK);
        *repeatDelay = HORIZONTAL_REPEAT_DELAY;
    } else if (right && !left) {
        movePiece(piece, MOVE_RIGHT, FIRST_BLOCK);
        *repeatDelay = HORIZONTAL_REPEAT_DELAY;
    }
}

//points more better
static int scoreForLines(int lines)
{
    switch (lines) {
        case ONE_LINE:
            return SCORE_ONE_LINE;
        case TWO_LINES:
            return SCORE_TWO_LINES;
        case THREE_LINES:
            return SCORE_THREE_LINES;
        case FOUR_LINES:
            return SCORE_FOUR_LINES;
        default:
            return NO_SCORE;
    }
}


int main(void)
{
    ActivePiece current;
    int fallCounter;
    int score;
    bool gameOver;
    bool running;
    int fallDelay;
    int cleared;
    int horizontalDelay;
    bool spaceDown;
    bool spaceWasDown;
    int baseFallDelay;

    if (gfx_init()) {
        return EXIT_FAILURE;
    }

    initPieceRandomizer();
    clearBoard();
    spawnPiece(&current);

    fallCounter = FIRST_BLOCK;
    horizontalDelay = FIRST_BLOCK;
    score = NO_SCORE;
    gameOver = false;
    running = true;
    spaceWasDown = false;
    baseFallDelay = NORMAL_FALL_DELAY/100;

    if (checkCollision(&current, current.x, current.y, current.rotation)) {
        gameOver = true;
    }

    while (running) {
        fallDelay = baseFallDelay;

        // Escape
        if (gfx_isKeyDown(SDLK_ESCAPE) ||
            (gameOver && gfx_isKeyDown(SDLK_RETURN))) {
            running = false;
        }

        if (!gameOver) {
            spaceDown = gfx_isKeyDown(SDLK_SPACE);
            if (spaceDown && !spaceWasDown) {
                rotatePiece(&current);
            }
            spaceWasDown = spaceDown;

            handleHorizontalMovement(&current, &horizontalDelay);

            if (gfx_isKeyDown(SDLK_DOWN)) {
                fallDelay = FAST_FALL_DELAY;
            }

            //drop piece when enougt frames
            fallCounter ++;

            if (fallCounter >= fallDelay) {
                fallCounter = FIRST_BLOCK;

                if (!movePiece(&current, FIRST_BLOCK, MOVE_DOWN)) {
                    /* A landed piece becomes part of the board. */
                    lockPiece(&current);
                    cleared = clearFullRows();
                    score += scoreForLines(cleared);

                    baseFallDelay = NORMAL_FALL_DELAY - (score / 100);
                    if (baseFallDelay < 5) {
                        baseFallDelay = 5;
                    }

                    spawnPiece(&current);
                    horizontalDelay = FIRST_BLOCK;

                    if (checkCollision(&current, current.x, current.y, current.rotation)) {
                        gameOver = true;
                    }
                }
            }
        }

        gfx_filledRect(TOP_LEFT,
                       TOP_LEFT,
                       gfx_screenWidth() - BLOCK_BORDER_THICKNESS,
                       gfx_screenHeight() - BLOCK_BORDER_THICKNESS,
                       BLACK);
        drawBoard();
        drawScore(score);

        if (gameOver) {
            drawGameOver();
        } else {
            drawPiece(&current);
        }

        gfx_updateScreen();
    }

    return EXIT_SUCCESS;
}
