#ifndef INPUT_H
#define INPUT_H

#include <stdbool.h>
#include <stddef.h>

bool read_text(const char *prompt, char *destination, size_t capacity);
bool read_integer(const char *prompt, int minimum, int maximum, int *value);

#endif
