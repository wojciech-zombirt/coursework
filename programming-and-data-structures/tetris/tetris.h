#ifndef TETRIS_H
#define TETRIS_H

#include <stdbool.h>

// Board and piece sizes.
#define BOARD_WIDTH  10
#define BOARD_HEIGHT 20
#define PIECE_SIZE    4
#define ROTATION_COUNT 4


#define CELL_SIZE  30
#define FRAME_DELAY_MS 30

#define NORMAL_FALL_DELAY 20
#define FAST_FALL_DELAY    2

#define HORIZONTAL_REPEAT_DELAY 4


#define EMPTY_CELL 0
#define BLOCK_CELL 1
#define PIVOT_CELL 2
#define NO_SCORE 0
#define FIRST_BLOCK 0
#define TOP_LEFT 0

#define CENTER_DIVISION 2
#define BLOCK_BORDER_THICKNESS 1
#define LENGTH_STRING 1

// for movePiece
#define MOVE_LEFT  -1
#define MOVE_RIGHT  1
#define MOVE_DOWN   1


#define ROTATION_0   0
#define ROTATION_90  1
#define ROTATION_180 2
#define ROTATION_270 3

//score
#define ONE_LINE    1
#define TWO_LINES   2
#define THREE_LINES 3
#define FOUR_LINES  4

#define SCORE_ONE_LINE    100
#define SCORE_TWO_LINES   300
#define SCORE_THREE_LINES 500
#define SCORE_FOUR_LINES  800

//score text
#define TEXT_SIZE_LIMIT 64
#define TEXT_CHAR_WIDTH   8
#define TEXT_CHAR_HEIGHT 16
#define TEXT_LINE_GAP     8

#define SCORE_SPACE_X 20
#define SCORE_SPACE_Y 20

#define GAME_OVER_BOX_WIDTH  (CELL_SIZE * 6)
#define GAME_OVER_BOX_HEIGHT (CELL_SIZE * 3)

//spawn piece at top center
#define SPAWN_X (BOARD_WIDTH / 2)
#define SPAWN_Y 1

typedef enum {
    PIECE_SQUARE,
    PIECE_I,
    PIECE_L,
    PIECE_L_MIRRORED,
    PIECE_N,
    PIECE_N_MIRRORED,
    PIECE_T,
    PIECE_COUNT
} PieceType;

typedef struct {
    int kind;
    int rotation;
    int x;
    int y;
} ActivePiece;

extern int board[BOARD_HEIGHT][BOARD_WIDTH];
extern const char pieces[PIECE_COUNT][ROTATION_COUNT][PIECE_SIZE][PIECE_SIZE];

void clearBoard(void);
bool checkCollision(const ActivePiece *piece, int x, int y, int rotation);
void lockPiece(const ActivePiece *piece);
int clearFullRows(void);

void initPieceRandomizer(void);
void spawnPiece(ActivePiece *piece);
bool movePiece(ActivePiece *piece, int dx, int dy);
void rotatePiece(ActivePiece *piece);

void getBlockPosition(int kind,
                      int rotation,
                      int pivotX,
                      int pivotY,
                      int row,
                      int col,
                      int *x,
                      int *y);

#endif
