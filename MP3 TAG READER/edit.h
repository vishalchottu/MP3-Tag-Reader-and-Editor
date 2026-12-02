#ifndef EDIT_H
#define EDIT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "types.h"

// Function prototype to validate edit operation arguments
int validate_edit_args(char *argv[]);

// Function prototype to edit the selected MP3 tag
int edit_tag(char *option, char *new_data, char *file_name);

#endif