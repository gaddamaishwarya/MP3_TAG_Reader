#ifndef MP3_HEADER_H            
#define MP3_HEADER_H

#include <stdio.h>
#include <string.h>

#define VIEW 	1       // Define constant for view operation
#define EDIT 	2       // Define constant for edit operation

struct MP3              // Structure to hold MP3 file information
{
    char *mp3_filename;
    FILE *org_mp3_fptr;
    FILE *dup_mp3_fptr;
    char given_tag[5];
};

int validate_cla(int argc, char *argv[], struct MP3 *mp3);      // Function to validate command line arguments
void view(struct MP3 *mp3);                         // Function to view MP3 tag information 
void edit(struct MP3 *mp3, char *new_name);         // Function to edit MP3 tag information
void toggle_endianess(struct MP3 *mp3, int *size);  // Function to toggle endianess
void print_tag_data(FILE * org_mp3_fptr);           // Function to print tag data
void tag_to_name(char *);                            // Function to convert tag to name

#endif
