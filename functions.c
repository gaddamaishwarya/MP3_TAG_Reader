#include "mp3_header.h"
#include<string.h>

int validate_cla(int argc, char *argv[], struct MP3 *mp3)		  // Function to validate command line arguments
{
	/* If no arguments are passed */
    if( argc == 1 )
    {
	printf("------------------------------------------------------------------------------\n");
	printf("ERROR: ./a.out : INVALID ARGUMENTS\n");
	printf("USAGE : To view please pass like: ./a.out -v mp3filename\n");
	printf("To edit please pass like: ./a.out -e -t/-a/-A/-m/-y/-c changing_text mp3filename\n");
	printf("To get help pass like : ./a.out --help\n");
	printf("------------------------------------------------------------------------------\n");
	return 0;
    }

    if( (strcmp(argv[1], "--help") == 0) ) 					// Help option 
    {
	printf("------------------------------->HELP<-----------------------------------------\n");
	printf("1. -v -> to view mp3 file contents\n");
	printf("2. -e -> to edit mp3 file contents\n");
	printf("\t\t2.1. -t -> to edit song title\n");
	printf("\t\t2.2. -a -> to edit artist name\n");
	printf("\t\t2.3. -A -> to edit album name\n");
	printf("\t\t2.4. -y -> to edit year\n");
	printf("\t\t2.5. -m -> to edit content\n");
	printf("\t\t2.6. -c -> to edit comment\n");
	printf("------------------------------------------------------------------------------\n");
	return 0; 
    }

    if(!strcmp(argv[1], "-v"))  							// View option
    {					
		if (argc!= 3)						// checking for correct number of arguments	
		{
			printf("--------------------------------------------------------------------------\n");
			printf("Invalid arguments for edit option\n");
			printf("To get help pass : ./a,out --help\n");
			printf("--------------------------------------------------------------------------\n");
			return 0;
		}
		else if(argc == 3)
		{
			char * ret = strstr(argv[2],".mp3");			// checking for .mp3 extension
			if(ret == NULL || strcmp(ret,".mp3")!= 0)		// invalid extension
			{
				printf("--------------------------------------------------------------------------\n");
				printf("Invalide at 3rd argument please enter valide entry\n");
				printf("3rd argument should have .mp3 file extensions\n");
				printf("--------------------------------------------------------------------------\n");
				return 0;
			}
			mp3->mp3_filename=argv[2];					// assigning mp3 filename
			return VIEW;
		}
    }
    
    if(!strcmp(argv[1], "-e"))							// Edit option
    {
		if (argc ==5)									// checking for correct number of arguments
		{
			if(!(strcmp(argv[2],"-t") || strcmp(argv[2],"-a") || strcmp(argv[2],"-A") || strcmp(argv[2],"-y") || strcmp(argv[2],"-m") || strcmp(argv[2],"-c")))
			{
				printf("--------------------------------------------------------------------------\n");
				printf("Invalide argument Aish please enter valide entry\n");
				printf("To get help pass : ./a.out --help\n");
				printf("--------------------------------------------------------------------------\n");
				return 0;
			}
			char * ret = strstr(argv[4],".mp3");		// checking for .mp3 extension
			if(ret== NULL || strcmp(ret,".mp3")!= 0)
			{
				printf("--------------------------------------------------------------------------\n");
				printf("Invalide at 5th argument please enter valide entry\n");
				printf("5th argument should have .mp3 file extensions\n");
				printf("--------------------------------------------------------------------------\n");
				return 0;
			}
			// assigning given tag based on user input
			if(strcmp(argv[2],"-t")==0)
			{
				strcpy(mp3->given_tag,"TIT2");
			}
			else if(strcmp(argv[2],"-a")==0)
			{
				strcpy(mp3->given_tag,"TPE1");
			}
			else if(strcmp(argv[2],"-A")==0)
			{
				strcpy(mp3->given_tag,"TALB");
			}	
			else if(strcmp(argv[2],"-y")==0)
			{
				strcpy(mp3->given_tag,"TYER");
			}
			else if(strcmp(argv[2],"-m")==0)
			{
				strcpy(mp3->given_tag,"TCON");
			}
			else if(strcmp(argv[2],"-c")==0)
			{
				strcpy(mp3->given_tag,"COMM");
			}
			mp3->mp3_filename=argv[4];  				// assigning mp3 filename
			return EDIT;
		}
		
		else if(argc !=5)						// incorrect number of arguments
		{
			printf("--------------------------------------------------------------------------\n");
			printf("Invalid arguments for edit option\n");
			printf("To get help pass : ./a.out --help\n");
			printf("--------------------------------------------------------------------------\n");
			return 0;
		}
    }
	// If none of the conditions match
	printf("--------------------------------------------------------------------------\n");
	printf("Invalide argument please enter valide entry\n");
	printf("To get help pass : ./a.out --help\n");
	printf("--------------------------------------------------------------------------\n");
	return 0;

}

void toggle_endianess(struct MP3 *mp3, int *size)  		// Function to toggle endianess
{
	char *ptr;
	ptr = (char*) size;
	for(int i=0;i<2;i++) 					// swapping bytes
	{
		char temp = ptr[i];					// temp variable to hold byte value
		ptr[i]=ptr[4-i-1];
		ptr[4-i-1]=temp;
	}
}