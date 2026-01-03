#include "serializationwriter.h"
#include "../type/types.h"

/**
 * @file
 * @brief this is serialization writer functionality
 */

int writeByte(byte buffer[], int size, int pointer, byte value)
{
    buffer[pointer++] = value;
    return pointer;
}

int writeShort(byte buffer[], int size, int pointer, Short value)
{
    buffer[pointer++] = (byte) ((value >> 8) & 0xff);
    buffer[pointer++] = (byte) ((value >> 0) & 0xff);
    return pointer;
}

int writeInt(byte buffer[], int size, int pointer, Int value)
{
    buffer[pointer++] = (byte) ((value >> 24) & 0xff);
    buffer[pointer++] = (byte) ((value >> 16) & 0xff);
    buffer[pointer++] = (byte) ((value >> 8) & 0xff);
    buffer[pointer++] = (byte) ((value >> 0) & 0xff);
    return pointer;
}

int writeLong(byte buffer[], int size, int pointer, Long value)
{
    buffer[pointer++] = (byte) ((value >> 56) & 0xff);
    buffer[pointer++] = (byte) ((value >> 48) & 0xff);
    buffer[pointer++] = (byte) ((value >> 40) & 0xff);
    buffer[pointer++] = (byte) ((value >> 32) & 0xff);
    buffer[pointer++] = (byte) ((value >> 24) & 0xff);
    buffer[pointer++] = (byte) ((value >> 16) & 0xff);
    buffer[pointer++] = (byte) ((value >> 8) & 0xff);
    buffer[pointer++] = (byte) ((value >> 0) & 0xff);
    return pointer;
}

int writeFloat(byte buffer[], int size, int pointer, float value)
{
    // IEEE754 single precision
    float_bits f;
    f.number = value;
    UInt bits = (f.float_parts.sign << 31) | (f.float_parts.exponent << 23) | f.float_parts.mantisa;
    pointer = writeInt(buffer, size, pointer, bits);

    return pointer;
}

int writeDouble(byte buffer[], int size, int pointer, double value)
{
    // IEEE754 double precision
    double_bits d;
    d.number = value;
    ULong bits = (d.double_parts.sign << 63) | (d.double_parts.exponent << 52) | d.double_parts.mantisa;
    pointer = writeLong(buffer, size, pointer, bits);

    return pointer;
}

int writeChar(byte buffer[], int size, int pointer, char value)
{
    // this is only for API's sake...to have separate functionality
    // because byte is really unsigned char
    buffer[pointer++] = (byte) ((value >> 8) & 0xff);
    buffer[pointer++] = (byte) ((value >> 0) & 0xff);
    return pointer;
}

int writeString(byte buffer[], int size, int pointer, String s)
{
    // size before string: (short)03 SBB
    pointer = writeShort(buffer, size, pointer, s.size);
    int i = 0;
    while (i < s.size)
    {
        pointer = writeChar(buffer, size, pointer, s.text[i]);
        i++;
    }
    return pointer;
}

int writePos(byte buffer[], int size, int pointer, pos p)
{
    pointer = writeInt(buffer, size, pointer, p.x);
    pointer = writeInt(buffer, size, pointer, p.y);
    return pointer;
}

int writeBlock(byte buffer[], int size, int pointer, Block b)
{
    pointer = writeShort(buffer, size, pointer, b.type);
    pointer = writePos(buffer, size, pointer, b.origin);
    for (int i = 0; i < 4; i++)
    {
        pointer = writePos(buffer, size, pointer, b.blocks[i]);
    }
    return pointer;
}

int writeDate(byte buffer[], int size, int pointer, Date d)
{
    pointer = writeInt(buffer, size, pointer, d.day);
    pointer = writeInt(buffer, size, pointer, d.month);
    pointer = writeInt(buffer, size, pointer, d.year);
    return pointer;
}

int writeTime(byte buffer[], int size, int pointer, Time t)
{
    pointer = writeInt(buffer, size, pointer, t.hour);
    pointer = writeInt(buffer, size, pointer, t.min);
    pointer = writeInt(buffer, size, pointer, t.sec);
    return pointer;
}

int writeSave(byte buffer[], int size, int pointer, SavedGame s)
{
    // we will check size later
    //header
    pointer = writeShort(buffer, size, pointer, VERSION);
    pointer = writeChar(buffer, size, pointer, 'S');
    pointer = writeChar(buffer, size, pointer, 'G');
    //data
    pointer = writeDate(buffer, size, pointer, s.date);
    pointer = writeTime(buffer, size, pointer, s.time);
    pointer = writeLong(buffer, size, pointer, s.points);
    for (int i = 0; i < 10; i++)
    {
        for (int j = 0; j < 20; j++)
        {
            pointer = writeByte(buffer, size, pointer, s.board[i][j]);
        }
    }
    pointer = writeBlock(buffer, size, pointer, s.currentBlock);
    pointer = writeBlock(buffer, size, pointer, s.nextBlock);
    //footer
    pointer = writeChar(buffer, size, pointer, 'S');
    pointer = writeChar(buffer, size, pointer, 'G');
    return pointer;
}