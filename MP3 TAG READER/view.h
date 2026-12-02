#ifndef VIEW_H
#define VIEW_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "types.h"

// Function prototype to validate view arguments
int validate_view_args(char *argv[]);

// Function prototype to read and display MP3 tags
int view_tag_reader(char *filename);

// Converts big-endian data to integer
unsigned int convert_big_to_little(unsigned char *buf);

#endif