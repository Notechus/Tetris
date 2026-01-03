#pragma once
#ifndef TETRIS_H_INCLUDED
#define TETRIS_H_INCLUDED

#include "../notche.h"
#include <string.h>
#include <time.h>
#include <gtk/gtk.h>

/**
 * Board width constant
 */
#define BOARD_WIDTH 10

/**
 * Board height constant
 */
#define BOARD_HEIGHT 20

/**
 * Points given for cleared line
 */
#define POINTS_FOR_LINE 500

/**
 * Bonus points for clearing every 10 lines
 */
#define BONUS_POINTS 1500

/**
 * Maximum level
 */
#define LEVEL_COUNT 20

/**
 * Enumeration of blocks colors - is 1-1 with FigureType enumeration
 */
typedef enum {
    EMPTY = 0, ICOLOR, JCOLOR, LCOLOR, OCOLOR, TCOLOR, SCOLOR, ZCOLOR
} x;

/**
 * Blocks colors
 */
static GdkRGBA IfigureColor;
static GdkRGBA JfigureColor;
static GdkRGBA LfigureColor;
static GdkRGBA TfigureColor;
static GdkRGBA OfigureColor;
static GdkRGBA ZfigureColor;
static GdkRGBA SfigureColor;
static GdkRGBA blankColor;

/**
 * Game variables
 */

/**
 * Game state board, contains values 0-7
 */
static byte board[BOARD_WIDTH][BOARD_HEIGHT];

/**
 * Player points
 */
static Long playerPoints = 0;

/**
 * Counts cleared lines
 */
static Short clearedLineCount = 0;

/**
 * Holds game state
 */
static State gameState = NONE;

/**
 * Timer for game loop
 */
gint64 timer;

/**
 * Predefined game speeds for levels
 */
static unsigned gameSpeeds[] = {
    1000, 886, 785, 695, 616, 546, 483, 428, 379, 336, 298,
    264, 234, 207, 183, 162, 144, 127, 113, 100
};

/**
 * Current level
 */
static int currentLevel = 0;

/**
 * Holds information about current block
 */
static Block currentBlock;

/**
 * Holds information about next block
 */
static Block nextBlock;

/**
 * Initialize game board and game state
 */
void initBoard();

/**
 * Returns value of the specified field
 */
byte getField(int x, int y);

/**
 * Returns random number in range (min,max)
 */
int randInRange(int min, int max);

/**
 * Sets value of the specified field
 */
void setField(int x, int y, byte f);

/**
 * Returns game state
 */
State getState();

/**
 * Sets game state to s
 */
void setState(State s);

/**
 * Returns player points value
 */
Long getPlayerPoints();

/**
 * Returns current block
 */
Block getCurrentBlock();

/**
 * Returns next block
 */
Block getNextBlock();

/**
 * Saves current game to the given buffer
 */
int saveGame(byte buffer[], Int bufferSize);

/**
 * Loads game from saved game
 */
int loadGame(SavedGame s);

/**
 * Moves current block by (x, y)
 */
int moveBlock(int x, int y);

/**
 * Rotates current block
 */
int rotateBlock();

/**
 * Generates next blocks nad returns it
 */
Block generateNext();

/**
 * Validates current block position
 */
int validatePosition(int x, int y);

/**
 * Validates y-axis (whether block can move down)
 */
int validateBottom();

/**
 * Redraws whole board
 */
void drawBoardN();

/**
 * Draws current block
 */
void drawCurrentBlock();

/**
 * Draws next block
 */
void drawNextBlock();

/**
 * Erases current block positions in array of buttons
 */
void eraseCurrentBlock();

/**
 * Runs main game loop
 */
int gameLoop();

// invisible from the outside

/*
 * Copies data from board array one row down - from (x,y) to (x,y+1)
 */
// void moveDownARow();

/**
 * Checks if any row is full and to be cleared, returns row number
 */
// int checkForClear();

/**
 * Updates bottom of the board - checks clear and clears if so
 */
// int updateBottom();

/**
 * Updates whole board - check loss, then clear
 */
// int updateBoard();

/**
 * Spawns block by adding it to the game state board (happens when it's not moving anymore)
 */
// void spawnBlock();

/**
 * Returns RGBA color of given block type x
 */
// GdkRGBA getPixColor(int x);

/**
 * Checks if any row is all full
 */
// int isNotEmpty(int x);

/**
 * Checks if small block of given x,y coordinates is inside whole block(tetrimono)
 */
// int isInside(int x, int y);

/**
 * Checks if block can be rotated
 */
// int canRotate();

/**
 * Validates positions and moves block down if it's possible, if not spawns new
 */
// void moveDown();

#endif
