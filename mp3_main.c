// Name: Gaddam Aishwarya
// Date: 6th Jan 2026
// Project Description: This project involves viewing and editing ID3v2 tags of MP3 files.It allows users to view existing tag information 
// and modify specific tags such as title, artist, album, year, genre, and comments.
// File: mp3_main.c

#include "mp3_header.h"

int main(int argc, char *argv[])        // Main function
{
    /* structure variable declaration */
    struct MP3 mp3;

    int ret = validate_cla(argc, argv, &mp3);
    if(ret == VIEW)
    {
        view(&mp3);                 // Call view function to display MP3 tag information
    }
    else if(ret == EDIT)
    {
        edit(&mp3, argv[3]);       // Call edit function to modify MP3 tag information
    }
    else
    {
        printf("Invalid Command Line Arguments\n");     // Error message for invalid arguments
    }
    return 0;
}