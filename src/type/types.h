#ifndef TYPE_H_INCLUDED
#define TYPE_H_INCLUDED

#include <inttypes.h>
#include <stdio.h>

/**
 *
 * This file contains definitions of every type used in program
 *
 */

/**
 * byte type as 8-bit unsigned integer
 */
typedef uint8_t byte;

/*
 * Short type as 16-bit signed integer
 */
typedef int16_t Short;

/**
 * Int type as 32-bit signed integer
 */
typedef int32_t Int;

/**
 * Long type as 64-bit signed integer
 */
typedef int64_t Long;

/**
 * UShort type as 16-bit unsigned integer
 */
typedef uint16_t UShort;

/**
 * UInt type as 32-bit unsigned integer
 */
typedef uint32_t UInt;

/**
 * ULong type as 64-bit unsigned integer
 */
typedef uint64_t ULong;

/**
 * Structure which allows us to get mantissa,exponent and sign from float bits
 */
typedef union
{
    // jailbreak: works
    float number;
    struct
    {
        unsigned int mantisa : 23;
        unsigned int exponent : 8;
        unsigned int sign : 1;
    } float_parts;
} float_bits;

/*
 * Structure which allows us to get mantissa,exponent and sign from double bits
 */
typedef union
{
    // jailbreak: works
    double number;
    struct
    {
        unsigned long long mantisa : 52; // musi być long long jeśli na danej maszynie long jest 32 bitowy
        unsigned long long exponent : 11;
        unsigned long long sign : 1;
    } double_parts;
} double_bits;

/**
 * C-style string with added length variable
 */
typedef struct
{
    Short size;
    char *text;
} String;

/**
 * Contains pointer to opened file and file size
 */
typedef struct
{
    FILE *opened_file;
    uint32_t byte_count;
} File;

/**
 * Cartesian point structure
 */
typedef struct
{
    // (x,y)
    float x;
    float y;
} Point;

/**
 * Same as up but int
 */
typedef struct
{
    Int x;
    Int y;
} pos;

/**
 * Date structure
 */
typedef struct
{
    Int day;
    Int month;
    Int year;
} Date;

/**
 * Time structure
 */
typedef struct
{
    Int hour;
    Int min;
    Int sec;
} Time;

/**
 * Enumeration containing all available figures type
 */
typedef enum
{
    IFigureE = 1, JFigureE, LFigureE, OFigureE, TFigureE, SFigureE, ZFigureE
} FigureType;

/**
 * Enumeration containing all available game states
 */
typedef enum
{
    PLAY, PAUSE, LOSS, NONE
} State;

/**
 * Structure containing data of given block(tetrimono)
 */
typedef struct
{
    FigureType type; // treat it as a short 2b
    pos blocks[4]; // 4 * 8b
    pos origin; // 8b
} Block;

/**
 * Structure containing data of 1 highscore
 */
typedef struct
{
    char name[20];
    Long points;
} HighscoreItem;

/**
 * Saved Game data - necessary to validate and load game from file
 */
typedef struct
{
    Date date; //12b
    Time time; //12b
    Long points; //8b
    byte board[10][20]; //20 * 10 * 1b
    Block currentBlock; // 42b
    Block nextBlock; //42b
} SavedGame;

#endif