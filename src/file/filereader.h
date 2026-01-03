#ifndef FR_H_INCLUDED
#define FR_H_INCLUDED

#include "../type/types.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#define MAX_HIGHSCORE 10

/**
 * Opens binary file with given name and returns reference
 */
File openFile(const char *name);

/**
 * Opens text file with given name and returns reference
 */
File openTextFile(const char *name);

/**
 * Creates text file with given name
 */
File createTextFile(const char *name);

/**
 * Creates binary file with given name
 */
File createFile(const char *name);

/**
 * Writes buffer data to the specified file
 */
void writeToFile(File f, byte buffer[], int size);

/**
 * Reads data from the specified file to the buffer
 */
void readFromFile(File f, byte buffer[], int size);

/**
 * Reads data from text file and returns char*[]
 */
Int readTextFile(File f, HighscoreItem buffer[], int bufferSize);

/**
 * Writes data to text file
 */
void writeTextFile(File f, HighscoreItem buffer[], int bufferSize);

/**
 * Compares t1 and t2, returns 1 if t1>t2, -1 if t1<t2, 0 otherwise
 */
int compareTime(Time t1, Time t2);

/**
 * Compares d1 and d2, returns 1 if d1>d2, -1 if d1<d2, 0 otherwise
 */
int compareDate(Date d1, Date d2);

/**
 * Closes opened file
 */
void closeFile(File f);

#endif
