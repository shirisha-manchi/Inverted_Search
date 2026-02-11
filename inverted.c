#include "inverted.h"

void validate_files(char *argv[], F_node **head)
{
    printf("---------------------------------------------------------------------\n");
    printf(YELLOW"                         FILES VALIDATION\n"RESET);
    printf("---------------------------------------------------------------------\n");
    int i=1;
    while(argv[i])
    {
        //checking if file is having extension or not
        char * ptr = strstr(argv[i],".");
    	if(ptr != NULL)
        {
            //checking if file is .txt or not
            if(strcmp(".txt",ptr) == 0)
            {
                FILE * fp = fopen(argv[i], "r");
                if(fp != NULL)
                {
                    fseek(fp,0,SEEK_END);
                    //checking if file is having data or not inside it
                    if(ftell(fp) != 0)
                    {
                        //checking if file is already present in linked list
                        int dup = check_duplicates(*head, argv[i]);
                        if(dup == 1)
                        {
                            printf(RED "%s => This file is repeated. so, it will not store in SLL\n"RESET,argv[i]);
                        }
                        else
                        {
                            int ret = insert_last(head, argv[i]);
                            if(ret == 1)
                            {
                                printf(GREEN "INFO : Successfull: inserting filename %s into file linked list\n"RESET,argv[i]); 
                            }
                        }
                    }
                    else
                    {
                        printf(RED"%s => This file is empty\n"RESET,argv[i]);
                        rewind(fp);
                    }
                }
                else
                {
                    printf(RED"%s => This file is not exist in the current directory\n"RESET, argv[i]);
                }
            }
            	
            else
            {
                printf(RED"%s => This file has not a .txt file\n"RESET, argv[i]);
            }

        }
        else
        {
            printf(RED"%s => This file has without extension\n"RESET,argv[i]);
        }

        i++;
    }
    printf("---------------------------------------------------------------------\n");
    //printing file names present in linked list
    int ret = print_filenames(*head);
    if(ret == 0)
    {
        printf("---------------------------------------------------------------------\n");
        printf(RED"NO files in the list\n"RESET);
        printf("---------------------------------------------------------------------\n");
    }
}

//checking duplicate filenames
int check_duplicates(F_node *head, char *f_name)
{
    if(head == NULL)
        return 0;
    F_node * temp = head;
    while(temp)
    {
        if(strcmp(temp->f_name,f_name) == 0)
            return 1;
        temp=temp->link;
    }
    return 0;
}

//inserting file names at last of linked list
int insert_last(F_node **head, char *f_name)
{
    F_node * new = malloc(sizeof(F_node));
    strcpy(new->f_name, f_name);
    new->link = NULL;
    if(*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }
    F_node * temp = *head;
    while(temp->link)
    {
        temp = temp->link;
    }
    temp->link = new;
    
    return SUCCESS;
}

//printing filenames in linked list
int print_filenames(F_node *head)
{
    if(head == NULL)
         return 0;
    printf("---------------------------------------------------------------------\n");
    printf(YELLOW"                  VALID FILES IN LINKED LIST\n"RESET);
    printf("---------------------------------------------------------------------\n");
    while(head)
    {
        printf(BG_CYAN"%s -> "RESET,head->f_name);
        head = head->link;
    }
    printf(BG_CYAN"NULL\n"RESET);
    printf("---------------------------------------------------------------------\n");
    return 1;
}

//finding index to insert word in hash table
int get_index(char *word)
{
    char ch = word[0];
    if(ch >='a' && ch<='z')
        return ch - 'a';
    else if(ch >= 'A' && ch<='Z')
        return ch - 'A';
    else
        return 26;
}