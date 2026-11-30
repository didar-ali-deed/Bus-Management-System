#include "input.h"

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool read_line(const char *prompt, char *buffer, size_t capacity) {
    if (capacity < 2) {
        return false;
    }

    fputs(prompt, stdout);
    if (fgets(buffer, (int)capacity, stdin) == NULL) {
        return false;
    }

    size_t length = strlen(buffer);
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[--length] = '\0';
        if (length > 0 && buffer[length - 1] == '\r') {
            buffer[--length] = '\0';
        }
        return true;
    }

    int next_character = getchar();
    if (next_character == '\n' || next_character == EOF) {
        return true;
    }

    while (next_character != '\n' && next_character != EOF) {
        next_character = getchar();
    }
    return false;
}

bool read_text(const char *prompt, char *destination, size_t capacity) {
    char buffer[256];

    for (;;) {
        if (!read_line(prompt, buffer, sizeof(buffer))) {
            if (feof(stdin)) {
                return false;
            }
            puts("Input is too long. Please try again.");
            continue;
        }

        char *start = buffer;
        while (isspace((unsigned char)*start)) {
            start++;
        }

        char *end = start + strlen(start);
        while (end > start && isspace((unsigned char)end[-1])) {
            end--;
        }

        size_t length = (size_t)(end - start);
        if (length == 0) {
            puts("This field cannot be empty.");
            continue;
        }
        if (length >= capacity) {
            puts("That value is too long. Please try again.");
            continue;
        }

        memcpy(destination, start, length);
        destination[length] = '\0';
        return true;
    }
}

bool read_integer(const char *prompt, int minimum, int maximum, int *value) {
    char buffer[128];

    for (;;) {
        if (!read_line(prompt, buffer, sizeof(buffer))) {
            if (feof(stdin)) {
                return false;
            }
            puts("Input is too long. Please enter a number.");
            continue;
        }

        char *start = buffer;
        while (isspace((unsigned char)*start)) {
            start++;
        }
        if (*start == '\0') {
            puts("Please enter a number.");
            continue;
        }

        errno = 0;
        char *end = NULL;
        long parsed_value = strtol(start, &end, 10);
        while (isspace((unsigned char)*end)) {
            end++;
        }

        if (errno == ERANGE || end == start || *end != '\0' ||
            parsed_value < minimum || parsed_value > maximum) {
            printf("Enter a whole number from %d to %d.\n", minimum, maximum);
            continue;
        }

        *value = (int)parsed_value;
        return true;
    }
}
