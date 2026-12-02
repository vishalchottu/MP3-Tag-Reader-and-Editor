/*
Name : vishal

Name of the project : MP3 TAG READER AND EDITOR

Date : 07/06/2026


Project Description :
The MP3 Tag Reader is a software application developed in C that allows users to view and modify metadata information stored in MP3 audio files. MP3 files contain ID3 tags that store details such as song title, artist name, album name, year, genre, and comments. This project reads the tag information from an MP3 file, displays it to the user, and provides options to edit and update the metadata without affecting the audio content.

Objectives

Read ID3 tags from MP3 files.
Display metadata such as title, artist, album, year, and genre.
Edit and update existing tag information.
Save the modified tags back to the MP3 file.
Provide a user-friendly command-line interface.

Features

View MP3 metadata details.
Edit song title, artist, album, year, genre, and comments.
Preserve audio data while modifying tags.
Error handling for invalid files and missing tags.
Fast and efficient file processing.

Applications

Music library management.
Organizing audio collections.
Updating incorrect song information.
Learning file handling and binary data manipulation in C.

Outcome
The project successfully demonstrates file handling, binary data processing, and metadata manipulation in MP3 files. It provides practical experience in working with real-world file formats and low-level programming concepts.
*/

#include <stdio.h>
#include <string.h>

#include "types.h"
#include "view.h"
#include "edit.h"

int main(int argc, char *argv[])
{
    if(argc == 3) // Check for view operation arguments count
    {
        if(strcmp(argv[1], "-v") == 0) // Check whether user selected view operation
        {
            if(validate_view_args(argv) == FAILURE) // Validate view arguments
            {
                printf("Invalid Arguments\n");  // Display error message
                return FAILURE;
            }

            view_tag_reader(argv[2]); // Call function to display MP3 tags
        }
        else
        {
            printf("Usage : ./a.out -v song.mp3\n"); // Display correct view usage
        }
    }
    else if(argc == 5) // Check for edit operation arguments count
    {
        if(strcmp(argv[1], "-e") == 0) // Check whether user selected edit operation
        {
            if(validate_edit_args(argv) == FAILURE)  // Validate edit arguments
            {
                printf("Invalid Edit Arguments\n"); // Display error message
                return FAILURE;
            }

            edit_tag(argv[2], argv[3], argv[4]);  // Call function to edit MP3 tag
        }
        else
        {
            printf("Usage : ./a.out -e <tag option> <new name> song.mp3\n"); // Display correct edit usage
        }
    }
    else
    {
         // Display help menu
        printf("\nUsage:\n");
        printf("./a.out -v song.mp3\n");
        printf("./a.out -e -t \"title\" song.mp3\n");
        printf("./a.out -e -a \"artist\" song.mp3\n");
        printf("./a.out -e -A \"album\" song.mp3\n");
        printf("./a.out -e -y \"year\" song.mp3\n");
        printf("./a.out -e -c \"content\" song.mp3\n");
        printf("./a.out -e -C \"composer\" song.mp3\n");
    }

    return SUCCESS;
}