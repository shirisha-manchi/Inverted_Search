#include "inverted.h"

int update_database(M_node *HT[], F_node **head)
{ 
    char new_file[30];
    printf(BG_CYAN"Enter the new text file: "RESET);
    scanf("%s",new_file);

    //validations
    //checking if file is having extension or not
        char * ptr = strstr(new_file,".");
    	if(ptr != NULL)
        {
            //checking if file is .txt or not
            if(strcmp(".txt",ptr) == 0)
            {
                FILE * fp = fopen(new_file, "r");
                if(fp != NULL)
                {
                    fseek(fp,0,SEEK_END);
                    //checking if file is having data or not inside it
                    if(ftell(fp) != 0)
                    {
                        //checking if file is already present in linked list
                        int dup = check_duplicates(*head, new_file);
                        if(dup == 1)
                        {
                            printf(RED"%s => This file is repeated. so, it will not store in SLL\n"RESET,new_file);
                            return FAILURE;
                        }
                        else
                        {
                            int ret = insert_first(head, new_file);
                            if(ret == 1)
                            {
                                printf(GREEN"INFO : Successfull: inserting filename %s into file linked list\n"RESET,new_file);
                            }
                        }
                    }
                    else
                    {
                        printf(RED"%s => This file is empty\n"RESET,new_file);
                        return FAILURE;
                    }
                     
                    rewind(fp);
                }
                else
                {
                    printf(RED"%s => This file is not exist in the current directory\n"RESET, new_file);
                    return FAILURE;
                }
            }
            	
            else
            {
                printf(RED"%s => This file has not a .txt file\n"RESET, new_file);
                return FAILURE;
            }

        }
        else
        {
            printf(RED"%s => This file has without extension\n"RESET,new_file);
            return FAILURE;
        }

        int ret = print_filenames(*head);
        
        create_database(HT, *head);

}

int insert_first(F_node **head, char *f_name)
{
	/* Creating the new node */
	F_node *new = malloc(sizeof(F_node));

	/* Check whether new node created or not */
	if (new == NULL)
	{
		return FAILURE;
	}

	/* Fill the parts of the node */
	strcpy(new->f_name,f_name);
	new->link = NULL;

	/* If list is empty */
	if (*head == NULL)
	{
		/*If *head is empty then create the first node */
		*head = new;
		return SUCCESS;
	}
	else
	{
		/* *head is not empty then store value i.e link in the temp variable */
		F_node *temp = *head;

		/* Stroring that new link in the head inserting the element at first */
		*head = new;

		/* Creating the link to next data */
		new -> link = temp;
	}
		
	return SUCCESS;
}