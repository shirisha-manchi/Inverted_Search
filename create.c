#include "inverted.h"
extern int update_flag;
void create_database(M_node *HT[], F_node *head)
{
    //traversing linked list to get filenames
    while (head)
    {
        FILE *fp = fopen(head->f_name, "r");

        char word[30];
        //reading word by word
        while (fscanf(fp, "%s", word) != EOF)
        {
            
            //hashing
            int index = get_index(word);

            //case1: HT[index] == NULL 
            if (HT[index] == NULL)
            {
                //creating main node
                M_node *mnew = malloc(sizeof(M_node));
                strcpy(mnew->word, word);
                mnew->file_count = 1;
                mnew->main_link = NULL;

                //creating sub node
                S_node *snew = malloc(sizeof(S_node));
                strcpy(snew->filename, head->f_name);
                snew->word_count = 1;
                snew->sub_link = NULL;
                
                //linking subnode to main node
                mnew->sub_link = snew;
                //storing main node at HT index
                HT[index] = mnew;
            }
            else
            {
                
                M_node *temp = HT[index];
                M_node *prev = NULL;

                // Traverse main nodes 
                while (temp && strcmp(temp->word, word) != 0)
                {
                    prev = temp;
                    temp = temp->main_link;
                }

                //case2: word not found in main list
                if (temp == NULL)
                {
                    // create main node
                    M_node *mnew = malloc(sizeof(M_node));
                    strcpy(mnew->word, word);
                    mnew->file_count = 1;
                    mnew->main_link = NULL;

                    // create sub node
                    S_node *snew = malloc(sizeof(S_node));
                    strcpy(snew->filename, head->f_name);
                    snew->word_count = 1;
                    snew->sub_link = NULL;

                    // link sub node to main node
                    mnew->sub_link = snew;

                    // APPEND at end (TAIL INSERT)
                    prev->main_link = mnew;
                }

                else
                {
                    /* WORD FOUND → traverse subnodes */
                    S_node *sub = temp->sub_link;
                    S_node *prev_sub = NULL;

                    while (sub && strcmp(sub->filename, head->f_name) != 0)
                    {
                        prev_sub = sub;
                        sub = sub->sub_link;
                    }

                    /* filename FOUND */
                    if (sub)
                    {
                        sub->word_count++;
                    }
                    else
                    {
                        /* filename NOT FOUND */
                        S_node *snew = malloc(sizeof(S_node));
                        strcpy(snew->filename, head->f_name);
                        snew->word_count = 1;
                        snew->sub_link = NULL;

                        prev_sub->sub_link = snew;
                        temp->file_count++;
                    }
                }
            }
        }
        printf(BG_GREEN"INFO : Successfull : Creation of DATABASE for file: %s\n"RESET,head->f_name);
        fclose(fp);
        if(update_flag == 1)
            break;
        head = head->link;
    }
    printf("\n");
}
