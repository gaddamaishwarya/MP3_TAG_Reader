#include "mp3_header.h"

void remaining_data(struct MP3 *mp3);                     // Function prototype for writing remaining data

void edit(struct MP3 *mp3, char *new_name)              // Function to edit MP3 tag information
{
    // Function implementation goes here
    mp3->dup_mp3_fptr = fopen("temp.mp3","w");

    // Opening original mp3 file
    mp3->org_mp3_fptr = fopen("sample.mp3","r");
    
    if(mp3->org_mp3_fptr == NULL)                   // Error handling
    {
        printf("Error opening file\n");
        return;
    }

    char header[10];
    fread(header,10,1,mp3->org_mp3_fptr);                       // read header
    fwrite(header,10,1,mp3->dup_mp3_fptr);                      // write header

    for(int i=0;i<6;i++)                                        // loop to read 6 frames
    {
        char TAG[5] ={0};
        int frame_size;

        fread(TAG,4,1,mp3->org_mp3_fptr);
        fwrite(TAG,4,1,mp3->dup_mp3_fptr);
        fread(&frame_size,sizeof(int),1,mp3->org_mp3_fptr);      // read frame size
        if(strcmp(TAG,mp3->given_tag) != 0)                      // TAG NOT FOUND
        {
            fwrite(&frame_size,sizeof(int),1,mp3->dup_mp3_fptr);
            
            toggle_endianess(mp3,&frame_size);                  // convert to big endian

            char flag[3];
            fread(flag,3,1,mp3->org_mp3_fptr);                  // read flags
            fwrite(flag,3,1,mp3->dup_mp3_fptr);                 // write flags

            for(int i = 0; i < frame_size-1; i++)
            {
                char ch;
                fread(&ch,sizeof(ch),1,mp3->org_mp3_fptr);      // read frame data
                fwrite(&ch,sizeof(ch),1,mp3->dup_mp3_fptr);     // write frame data
            }
        }
        else      // TAG IS FOUND
        {
            int new_frame_size;                                 // new frame size
            new_frame_size = strlen(new_name)+1;                // length of new frame size
            toggle_endianess(mp3,&new_frame_size);              // convert to big endian
            toggle_endianess(mp3,&frame_size);
            fwrite(&new_frame_size,sizeof(int),1,mp3->dup_mp3_fptr);  // write new frame size

            char flag[3];
            fread(flag,3,1,mp3->org_mp3_fptr);                  // read flags
            fwrite(flag,3,1,mp3->dup_mp3_fptr);                 // write flags

            fseek(mp3->org_mp3_fptr,(frame_size-1),SEEK_CUR);     // skip old frame data

            fwrite(new_name,strlen(new_name),1,mp3->dup_mp3_fptr); // write new frame data
            break;
        }

    }
    remaining_data(mp3);                                           // write remaining data
    remove(mp3->mp3_filename);                                     // remove original file
    rename("temp.mp3",mp3->mp3_filename);                          // rename temp file to original file name
    fclose(mp3->org_mp3_fptr);
    fclose(mp3->dup_mp3_fptr);
}

void remaining_data(struct MP3 *mp3)                            // Function to write remaining data
{
    char ch;
    
    while(fread(&ch,sizeof(ch),1,mp3->org_mp3_fptr)==1)             // read remaining data
    {
        fwrite(&ch,sizeof(ch),1,mp3->dup_mp3_fptr);                 // write remaining data
    }
}