#include "view.h"

// Converts 4-byte big-endian data to integer
unsigned int convert_big_to_little(unsigned char *buf)
{
    return ((unsigned int)buf[0] << 24) |
           ((unsigned int)buf[1] << 16) |
           ((unsigned int)buf[2] << 8)  |
           ((unsigned int)buf[3]);
}

// Validates command-line arguments for view operation
int validate_view_args(char *argv[])
{
    if(strcmp(argv[1], "-v") != 0)  // Check whether option is -v
    {
        printf("ERROR : Invalid option\n"); // Display invalid option message
        return FAILURE;
    }

    char *ext = strrchr(argv[2], '.'); // Extract file extension

    if(ext == NULL || strcmp(ext, ".mp3") != 0) // Check whether file is MP3
    {
        printf("ERROR : Not an MP3 file\n"); // Display error message
        return FAILURE;
    }

    return SUCCESS;
}

// Reads and displays MP3 tag information
int view_tag_reader(char *filename)
{
    FILE *fptr = fopen(filename, "r");  // Open MP3 file

    if(fptr == NULL) // Check whether file opened successfully
    {
        printf("ERROR : Unable to open file\n"); // Display error message
        return FAILURE;
    }

    char id[4]; // Store ID3 identifier
    fread(id, 1, 3, fptr); // Read first 3 bytes
    id[3] = '\0'; // Add string terminator

    if(strcmp(id, "ID3") != 0)  // Check for ID3 tag
    {
        printf("ID3 tag not found\n");  // Display error message
        fclose(fptr); // Close file
        return FAILURE;
    }

    unsigned char version[2]; // Store version number

    fread(version, 1, 2, fptr);  // Read ID3 version

    printf("\n");
    printf("----------------------------------------\n");
    printf("MP3 TAG READER AND EDITOR\n");
    printf("----------------------------------------\n");
    printf("ID3 Version : 2.%d.0\n\n", version[0]);

    fseek(fptr, 5, SEEK_CUR); // Skip remaining header bytes

    while (1)
    {  
       char frame_id[5]; // Store frame ID

       if (fread(frame_id, 1, 4, fptr) != 4) // Read frame ID
        break;

       frame_id[4] = '\0'; // Null terminate frame ID
 
       if (frame_id[0] == '\0') // Check for end of frames
        break;

       unsigned char size_buf[4]; // Store frame size

       fread(size_buf, 1, 4, fptr); // Read frame size

       unsigned int size = convert_big_to_little(size_buf); // Convert frame size

       fseek(fptr, 2, SEEK_CUR); // Skip flag bytes

       unsigned char encoding; // Store encoding byte

       fread(&encoding, 1, 1, fptr); // Read encoding byte

       size--; // Exclude encoding byte from size

       char *data = malloc(size + 1); // Allocate memory for frame data

       fread(data, 1, size, fptr); // Read frame content

       data[size] = '\0'; // Null terminate string

       if(strcmp(frame_id,"TIT2")==0) // Check Title frame
        printf("Title    : %s\n",data);

       else if(strcmp(frame_id,"TPE1")==0) // Check Artist frame
        printf("Artist   : %s\n",data);

       else if(strcmp(frame_id,"TALB")==0)  // Check Album frame
        printf("Album    : %s\n",data);

       else if(strcmp(frame_id,"TYER")==0) // Check Year frame
        printf("Year     : %s\n",data);

       else if(strcmp(frame_id,"TCON")==0) // Check Content/genre frame
        printf("Content  : %s\n",data);

       else if(strcmp(frame_id,"COMM")==0) // Check Comment/composer frame
        printf("Composer : %s\n",data);

       free(data); // Free allocated memory
    }

    printf("----------------------------------------\n");

    fclose(fptr); // Close MP3 file
    
    return SUCCESS;
}