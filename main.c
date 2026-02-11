#include "inverted.h"

int update_flag;
int first_create;
int main(int argc, char *argv[])
{
    F_node *head = NULL;
    M_node *HT[27];

	//initially HT all pointers making NULL
    for (int i = 0; i < 27; i++)
        HT[i] = NULL;
    // Validate_files
	if(argc == 1)
	{
		printf("---------------------------------------------------------------------\n");
		printf("INFO : Insufficient arguments\n");
		printf("Please pass the arguments like a.out <txt file>\n");
		printf("---------------------------------------------------------------------\n");
		return 0;
	}
	validate_files(argv, &head);

    int option;
    do
    {
		printf("---------------------------------------------------------------------\n");
		printf("Select your choice among following operations:\n1. Create Database\n2. Display Database\n3. Save Database\n4. Search\n5. Update Database\n6. Exit\n");
		printf("---------------------------------------------------------------------\n");
		printf(BG_CYAN"Enter your choice :"RESET);
		scanf("%d", &option);

		switch (option)
		{
			case 1:
			if(first_create == 0)
			{
				create_database(HT, head);
				first_create = 1;
			}
			else
				printf(BR_RED"Cannot create database multiple times\n"RESET);
			break;

			case 2:
			if(first_create == 0)
			{
				printf(BR_RED"Database not created yet\nNo data to display\n"RESET);
				break;
			}
			display_database(HT);
			break;

			case 3:
			if(first_create == 0)
			{
				printf(RED"Cannot save Database before Creation\n"RESET);
				break;
			}
				save_database(HT);
				break;

			case 4:
			if(first_create == 0)
			{
				printf(BR_RED"Database not created yet\nNo data to search\n"RESET);
				break;
			}
			search_database(HT);
			break;

			case 5:
			update_flag = 1;
			if(first_create == 0)
			{
				printf(BR_RED"Cannot update database before creating\n"RESET);
				break;
			}
			update_database(HT, &head);
			break;

			case 6:
			printf("Exiting................\n");
			break;

			default:
			printf(BR_RED"INFO : Please enter the valid option\n"RESET);
		}
    }while( option != 6 );

    return 0;
}
