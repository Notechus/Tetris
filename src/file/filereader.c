#include "filereader.h"

/**
 * @file
 * @brief this is file reader functionality
 */

File openFile(const char *name) {
    // mode must be either wb or rb
    File f;
    f.opened_file = fopen(name, "rb");
    if (f.opened_file == NULL) {
        printf("File couldn't be opened.");
        f.byte_count = 0;
        return f;
    }
    fseek(f.opened_file, 0L, SEEK_END);
    f.byte_count = ftell(f.opened_file);
    fseek(f.opened_file, 0, SEEK_SET);
    return f;
}

File openTextFile(const char *name) {
    File f;
    f.opened_file = fopen(name, "r");
    if (f.opened_file == NULL) {
        printf("File couldn't be opened.");
        f.byte_count = 0;
        return f;
    }
    fseek(f.opened_file, 0L, SEEK_END);
    f.byte_count = ftell(f.opened_file);
    fseek(f.opened_file, 0, SEEK_SET);
    return f;
}

File createTextFile(const char *name) {
    File f;
    f.opened_file = fopen(name, "w");
    if (f.opened_file == NULL) {
        printf("File couldn't be opened.");
        f.byte_count = 0;
        return f;
    }

    f.byte_count = ftell(f.opened_file);
    return f;
}

File createFile(const char *name) {
    // mode must be either wb or rb
    File f;
    f.opened_file = fopen(name, "wb");
    if (f.opened_file == NULL) {
        printf("File couldn't be opened.");
        f.byte_count = 0;
        return f;
    }
    f.byte_count = 0;
    return f;
}

void writeToFile(File f, byte buffer[], int size) {
    size_t ret_code = fwrite(buffer, sizeof *buffer, size, f.opened_file);
    if (ret_code < (int) sizeof(buffer)) {
        if (ferror(f.opened_file)) {
            printf("Error occured while writing to file.\n");
        }
    }
}

void readFromFile(File f, byte buffer[], int size) {
    // usually size will be the file size
    size_t ret_code = fread(buffer, sizeof *buffer, size, f.opened_file);
    if (ret_code == size) printf("Data were read successfully.\n");
    else {
        printf("%lu,%d\n", ret_code, size);
        // error handler
        if (feof(f.opened_file)) printf("Unexpected end of file.\n");
        else if (ferror(f.opened_file)) printf("Error reading file.");
    }
}

Int readTextFile(File f, HighscoreItem buffer[], int bufferSize) {
    if (f.opened_file == NULL) return 0;
    Int i = 0;

    while (i < bufferSize) {
        int lp = 0;
        int scanned = fscanf(f.opened_file, "%d %19s %" SCNd64, &lp, buffer[i].name, &buffer[i].points);
        if (scanned != 3) {
            /* EOF or malformed line — stop reading */
            break;
        }
        i++;
    }
    return i;
}

void writeTextFile(File f, HighscoreItem buffer[], int bufferSize) {
    for (int i = 0; i < bufferSize; i++) {
        fprintf(f.opened_file, "%d %s %"PRId64"\n", i + 1, buffer[i].name, buffer[i].points);
    }
}


int compareTime(Time t1, Time t2) {
    if (t1.hour > t2.hour) return 1;
    else if (t1.hour < t2.hour) return -1;
    if (t1.hour == t2.hour) {
        if (t1.min > t2.min) return 1;
        else if (t1.min < t2.min) return -1;
        else if (t1.sec > t2.sec) return 1;
        else if (t1.sec < t2.sec) return -1;
        else return 0;
    }
    return 0;
}

int compareDate(Date d1, Date d2) {
    if (d1.year > d2.year) return 1;
    else if (d1.year < d2.year) return -1;
    if (d1.year == d2.year) {
        if (d1.month > d2.month) return 1;
        else if (d1.month < d2.month) return -1;
        else if (d1.day > d2.day) return 1;
        else if (d1.day < d2.day) return -1;
        else return 0;
    }
    return 0;
}

void closeFile(File f) {
    f.byte_count = 0;
    fclose(f.opened_file);
}
