#include "mp3_header.h"
#include<string.h>
void view(struct MP3 *mp3)                      // Function to view MP3 tag information
{

    mp3->org_mp3_fptr = fopen(mp3->mp3_filename,"r");       // Opening original mp3 file
    if(mp3->mp3_filename == NULL)                           // Error handling
    {
        printf("Error:Unable to open file\n");
        return;
    }
    fseek(mp3->org_mp3_fptr,10,SEEK_CUR);                     // Skipping header
    char TAG[5];

    printf("-----------------------------SELECTED VIEW DETAILS---------------------------------\n\n");
    printf("-----------------------------------------------------------------------------------\n");
    printf("\t\t MG3 TAG READER AND EDITOR FOR ID3v2\t\t\n");
    printf("-----------------------------------------------------------------------------------\n");
    
    for(int i=0;i<6;i++)
    {
        TAG[4] = '\0';
        fread(TAG,4,1,mp3->org_mp3_fptr);                    // reading tag

        int frame_size;
        fread(&frame_size,sizeof(int),1,mp3->org_mp3_fptr);   // reading frame size
        toggle_endianess(mp3,&frame_size);                    // converting to little endian
        fseek(mp3->org_mp3_fptr,3,SEEK_CUR);                 // skipping flags
        tag_to_name(TAG);                                    // converting tag to name
        for(int j=0;j<(frame_size-1);j++)
        {
            char ch;
            fread(&ch,sizeof(ch),1,mp3->org_mp3_fptr);      // reading frame data
            printf("%c",ch);
        }
        printf("\n");
    }
    printf("-----------------------------------------------------------------------------------\n");
    printf("---------------------------DETAILS DISPLAYED SUCCESSFULLY--------------------------\n");
}
void tag_to_name(char * TAG)                        // Function to convert tag to name
{
    if(strcmp (TAG,"TIT2")==0)                      // Title tag
    {
        printf("TITLE\t\t:\t");
    }
    else if(strcmp(TAG,"TPE1")==0)                  // Artist tag  
    {
        printf("ARTIST\t\t:\t");
    }
    else if(strcmp(TAG,"TALB")==0)                  // Album tag
    {
        printf("ALBUM\t\t:\t");
    }
    else if(strcmp(TAG,"TYER")==0)                  // Year tag
    {
        printf("YEAR\t\t:\t");
    }
    else if(strcmp(TAG,"TCON")==0)                  // Music tag
    {   
        printf("MUSIC\t\t:\t");
    }
    else if(strcmp(TAG,"COMM")==0)                  // Comment tag
    {
        printf("COMMENT\t\t:\t");
    }
    else
    {
        printf("Tag not found: ");              // Unknown tag
        return; 
    }
}