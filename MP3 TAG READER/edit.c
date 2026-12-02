#include "edit.h"

// Convert big-endian bytes to integer
static unsigned int big_to_int(unsigned char *buf)
{
    return ((unsigned int)buf[0] << 24) |
           ((unsigned int)buf[1] << 16) |
           ((unsigned int)buf[2] << 8)  |
           ((unsigned int)buf[3]);
}

// Convert integer to big-endian bytes
static void int_to_big(unsigned int value, unsigned char *buf)
{
    buf[0] = (value >> 24) & 0xFF;
    buf[1] = (value >> 16) & 0xFF;
    buf[2] = (value >> 8) & 0xFF;
    buf[3] = value & 0xFF;
}

// Validate edit command-line arguments
int validate_edit_args(char *argv[])
{
    if(strcmp(argv[1], "-e") != 0) // Check whether option is -e
        return FAILURE;

    char *ext = strrchr(argv[4], '.'); // Extract file extension

    if(ext == NULL || strcmp(ext, ".mp3") != 0) // Verify MP3 file
        return FAILURE;

    return SUCCESS;
}

// Edit selected MP3 tag
int edit_tag(char *option, char *new_data, char *file_name)
{
    FILE *src = fopen(file_name, "r"); // Open source MP3 file

    if(src == NULL) // Check whether file opened successfully
    {
        printf("ERROR : Unable to open source file\n"); // Display error message
        return FAILURE;
    }

    FILE *temp = fopen("temp.mp3", "w"); // Create temporary MP3 file

    if(temp == NULL) // Check whether temp file created
    {
        fclose(src);
        return FAILURE;
    }

    char frame_to_edit[5]; // Store target frame ID

    if(strcmp(option,"-t") == 0)
        strcpy(frame_to_edit,"TIT2"); // Select Title frame
    else if(strcmp(option,"-a") == 0)
        strcpy(frame_to_edit,"TPE1"); // Select Artist frame
    else if(strcmp(option,"-A") == 0)
        strcpy(frame_to_edit,"TALB"); // Select Album frame
    else if(strcmp(option,"-y") == 0)
        strcpy(frame_to_edit,"TYER"); // Select Year frame
    else if(strcmp(option,"-c") == 0)
        strcpy(frame_to_edit,"TCON"); // Select Content/Genre frame
    else if(strcmp(option,"-C") == 0)
        strcpy(frame_to_edit,"COMM"); // Select Comment/composer frame
    else
    {
        printf("Unsupported edit option\n"); // Display invalid option message
        fclose(src);
        fclose(temp);
        return FAILURE;
    }

    char header[10]; // Store ID3 header

    fread(header,1,10,src); // Read ID3 header
    fwrite(header,1,10,temp); // Write ID3 header to temp file

    while(1)
    {
       char frame_id[5]; // Store frame ID

       if(fread(frame_id,1,4,src) != 4) // Read frame ID
        break;

       frame_id[4] = '\0'; // Null terminate frame ID

       if(frame_id[0] == '\0')  // Check for end of frames
        break;

       unsigned char size_buf[4]; // Store frame size bytes

       fread(size_buf,1,4,src);  // Read frame size

       unsigned int size = big_to_int(size_buf); // Convert frame size to integer

       char flags[2]; // Store frame flags

       fread(flags,1,2,src); // Read frame flags

       unsigned char encoding; // Store encoding type

       fread(&encoding,1,1,src); // Read encoding byte

       char *data = malloc(size - 1); // Allocate memory for frame data

       fread(data,1,size - 1,src); // Read frame content

       if(strcmp(frame_id,frame_to_edit) == 0) // Check target frame
       { 
          fwrite(frame_id,1,4,temp); // Write frame ID

          unsigned int new_size = strlen(new_data) + 1; // Calculate updated frame size

          unsigned char new_size_buf[4]; // Store updated size

          int_to_big(new_size,new_size_buf); // Convert new size to big-endian format

          fwrite(new_size_buf,1,4,temp); // Write updated frame size

          fwrite(flags,1,2,temp);  // Write frame flags

          encoding = 0; // Set encoding type

          fwrite(&encoding,1,1,temp); // Write encoding byte

          fwrite(new_data,1,strlen(new_data),temp); // Write updated tag data
       }
       else
       {
          fwrite(frame_id,1,4,temp);  // Copy frame ID

          fwrite(size_buf,1,4,temp);  // Copy frame size

          fwrite(flags,1,2,temp); // Copy frame flags

          fwrite(&encoding,1,1,temp); // Copy encoding byte

          fwrite(data,1,size - 1,temp); // Copy existing frame content
       }

       free(data); // Free allocated memory

       if(strcmp(frame_id,"COMM") == 0) // Stop after processing last required frame
       {
          break;
       }
    }

    int ch; // Store audio data byte

    while((ch = fgetc(src)) != EOF) // Copy remaining MP3 data
    {
        fputc(ch,temp); // Write audio data to temp file
    }

    fclose(src);  // Close source file

    fclose(temp); // Close temp file

    remove(file_name); // Delete original MP3 file
    
    rename("temp.mp3", file_name); // Rename temp file to original file

    printf("Tag Edited Successfully\n"); // Display success message

    return SUCCESS;
}