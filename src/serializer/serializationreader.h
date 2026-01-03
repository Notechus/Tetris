#ifndef SR_H_INCLUDED
#define SR_H_INCLUDED

#include "../notche.h"
#include <stdlib.h>
#include <sys/stat.h>

/**
 * File format version
 */
#define VERSION 0x0001

/**
 * Reads byte from byte buffer to array, at given pointer
 */
byte readByte(byte buffer[], int size, int pointer);

/**
 * Reads short from byte buffer to array
 */
Short readShort(byte buffer[], int size, int pointer);

/**
 * Reads int from byte buffer to array
 */
Int readInt(byte buffer[], int size, int pointer);

/**
 * Reads long from byte buffer to array
 */
Long readLong(byte buffer[], int size, int pointer);

/**
 * Reads float from byte buffer to array
 */
float readFloat(byte buffer[], int size, int pointer);

/**
 * Reads double from byte buffer to array
 */
double readDouble(byte buffer[], int size, int pointer);

/**
 * Reads char from byte buffer to array
 */
char readChar(byte buffer[], int size, int pointer);

/**
 * Reads String from byte buffer to array
 */
String readString(byte buffer[], int size, int pointer);

/**
 * Reads date from byte buffer to array
 */
Date readDate(byte buffer[], int size, int pointer);

/**
 * Reads time struct from byte buffer to array
 */
Time readTime(byte buffer[], int size, int pointer);

/**
 * Reads block struct from byte buffer to array
 */
Block readBlock(byte buffer[], int size, int pointer);

/**
 * Reads saved game struct from byte buffer to array
 */
SavedGame readSavedGame(byte buffer[], int size, int pointer, int *modified, char *filepath);

#endif
