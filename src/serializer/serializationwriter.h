#ifndef SW_H_INCLUDED
#define SW_H_INCLUDED

#include "../type/types.h"
#include <string.h>

/**
 * File format version
 */
#define VERSION 0x0001

/**
 * Writes byte value into buffer array
 */
int writeByte(byte buffer[], int size, int pointer, byte value);

/**
 * Writes Short value into buffer array
 */
int writeShort(byte buffer[], int size, int pointer, Short value);

/**
 * Writes Int value into buffer array
 */
int writeInt(byte buffer[], int size, int pointer, Int value);

/**
 * Writes Long value into buffer array
 */
int writeLong(byte buffer[], int size, int pointer, Long value);

/**
 * Writes float value into buffer array
 */
int writeFloat(byte buffer[], int size, int pointer, float value);

/**
 * Writes double value into buffer array
 */
int writeDouble(byte buffer[], int size, int pointer, double value);

/**
 * Writes char value into buffer array
 */
int writeChar(byte buffer[], int size, int pointer, char value);

/**
 * Writes String into buffer array
 */
int writeString(byte buffer[], int size, int pointer, String s);

/**
 * Writes Block into buffer array
 */
int writeBlock(byte buffer[], int size, int pointer, Block b);

/**
 * Writes Date into buffer array
 */
int writeDate(byte buffer[], int size, int pointer, Date d);

/**
 * Writes Time into buffer array
 */
int writeTime(byte buffer[], int size, int pointer, Time t);

/**
 * Writes SavedGame into buffer array
 */
int writeSave(byte buffer[], int size, int pointer, SavedGame s);

#endif // SW_H_INCLUDED
