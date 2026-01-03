#include "serializationreader.h"
#include "../type/types.h"

/**
 * @file
 * @brief this is serialization reader functionality
 */

byte readByte(byte buffer[], int size, int pointer)
{
    return buffer[pointer];
}

Short readShort(byte buffer[], int size, int pointer)
{
    return (Short) (buffer[pointer] << 8 | buffer[pointer + 1]);

}

Int readInt(byte buffer[], int size, int pointer)
{
    return (Int) (buffer[pointer] << 24 | buffer[pointer + 1] << 16) |
           (buffer[pointer + 2] << 8 | buffer[pointer + 3]);
}

Long readLong(byte buffer[], int size, int pointer)
{
    return (Long) (buffer[pointer] << 56 | buffer[pointer + 1] << 48 | buffer[pointer + 2] << 40 |
                   buffer[pointer + 3] << 32) |
           (buffer[pointer + 4] << 24 | buffer[pointer + 5] << 16 | buffer[pointer + 6] << 8 |
            buffer[pointer + 7]);
}

float readFloat(byte buffer[], int size, int pointer)
{
    // 1bit, 8bit, 23bit
    float_bits f;
    Int se = readInt(buffer, size, pointer);
    f.float_parts.sign = (se & 0x80000000) >> 31;
    f.float_parts.exponent = (se & 0x7f800000) >> 23;
    f.float_parts.mantisa = (se & 0x7fffff);

    return f.number;
}

double readDouble(byte buffer[], int size, int pointer)
{
    // 1bit, 11bit, 52bit
    double_bits d;
    Long se = readLong(buffer, size, pointer);
    d.double_parts.sign = (se & 0x8000000000000000L) >> 63;
    d.double_parts.exponent = (se & 0x7ff0000000000000L) >> 52;
    d.double_parts.mantisa = (se & 0x3ffffffffffffL);

    return d.number;
}

char readChar(byte buffer[], int size, int pointer)
{
    char value = (buffer[pointer] << 8 | buffer[pointer + 1]);
    return value;
}

String readString(byte buffer[], int size, int pointer)
{
    String res;
    res.size = readShort(buffer, size, pointer);
    res.text = (char *) calloc(res.size + 1, sizeof(char));
    int tmp = pointer + 2;
    for (int i = 0; i < res.size; i++)
    {
        res.text[i] = readChar(buffer, size, tmp);
        tmp += 2;
    }
    res.text[res.size] = '\0';
    return res;
}

Date readDate(byte buffer[], int size, int pointer)
{
    Date d;
    d.day = readInt(buffer, size, pointer);
    d.month = readInt(buffer, size, pointer + 4);
    d.year = readInt(buffer, size, pointer + 8);
    return d;
}

Time readTime(byte buffer[], int size, int pointer)
{
    Time t;
    t.hour = readInt(buffer, size, pointer);
    t.min = readInt(buffer, size, pointer + 4);
    t.sec = readInt(buffer, size, pointer + 8);
    return t;
}

pos readPos(byte buffer[], int size, int pointer)
{
    pos p;
    p.x = readInt(buffer, size, pointer);
    p.y = readInt(buffer, size, pointer + 4);
    return p;
}

Block readBlock(byte buffer[], int size, int pointer)
{
    Block b;
    b.type = readShort(buffer, size, pointer);
    b.origin = readPos(buffer, size, pointer + 2);
    int tmp = pointer + 10;
    for (int i = 0; i < 4; i++)
    {
        b.blocks[i] = readPos(buffer, size, tmp);
        tmp += 8;
    }
    return b;
}

SavedGame readSavedGame(byte buffer[], int size, int pointer, int *modified, char *filepath)
{
    SavedGame s;
    Short versionH;
    char header[2], footer[2];
    // check header
    versionH = readShort(buffer, size, pointer);
    header[0] = readChar(buffer, size, pointer + 2);
    header[1] = readChar(buffer, size, pointer + 4);
    if (versionH != VERSION || (header[0] != 'S' && header[1] != 'G'))
    {
        printf("Error loading saved game: wrong header\n");
        *modified = 1;
        return s;
    }
    //get data
    Date d = readDate(buffer, size, pointer + 6);
    Time t = readTime(buffer, size, pointer + 18);
    // check if save wasn't tampered
    struct stat attribs;
    stat(filepath, &attribs);
    struct tm *timeinfo;
    timeinfo = localtime(&attribs.st_mtime);
    Date attrDate;
    attrDate.day = timeinfo->tm_mday;
    attrDate.month = timeinfo->tm_mon;
    attrDate.year = timeinfo->tm_year;
    Time attrTime;
    attrTime.hour = timeinfo->tm_hour;
    attrTime.min = timeinfo->tm_min;
    attrTime.sec = timeinfo->tm_sec;
    if (compareDate(d, attrDate) == -1)
    {
        *modified = 1;
        return s;
    }
    if (compareTime(t, attrTime) == -1)
    {
        *modified = 1;
        return s;
    }
    d.month += 1;
    d.year += 1900;
    Long points = readLong(buffer, size, pointer + 30);
    byte board[10][20];
    int tmp = pointer + 38;
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 20; j++)
        {
            board[i][j] = readByte(buffer, size, tmp);
            tmp++;
        }
    }
    Block b = readBlock(buffer, size, tmp);
    Block b1 = readBlock(buffer, size, tmp + 42);
    // check footer
    footer[0] = readChar(buffer, size, tmp + 84);
    footer[1] = readChar(buffer, size, tmp + 86);
    if (footer[0] != 'S' && footer[1] != 'G')
    {
        printf("Error loading saved game: wrong footer\n");
        *modified = 1;
        return s;
    }
    s.date = d;
    s.time = t;
    s.points = points;
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 20; j++)
        {
            s.board[i][j] = board[i][j];
        }
    }
    s.currentBlock = b;
    s.nextBlock = b1;
    return s;
}