#include "inverted.h"

void display_database(M_node *HT[])
{
    printf("---------------------------------------------------------------------\n");
    printf(YELLOW"                          DISPLAY DATABASE\n"RESET);
    printf("---------------------------------------------------------------------\n");
    printf(BG_MAGENTA"%-15s%-15s%-15s%-15s%-15s\n"RESET,"INDEX","WORD","FILE_COUNT","FILE_NAME","WORD_COUNT");
    
    for(int i=0;i<27;i++)
    {
        if(HT[i] != NULL)
        {
            M_node *main_temp=HT[i];
            while(main_temp)
            {
                S_node *sub_temp=main_temp->sub_link;
                while(sub_temp)
                {
                    if(sub_temp == main_temp->sub_link)
                    {
                        printf("%-15d",i);                                                  //index column
                        printf("%-15s%-15d",main_temp->word,main_temp->file_count);         //word and filecount
                    }
                    else
                    {
                        printf("%-15s","");                                 //index column
                        printf("%-15s%-15s","","");                         //word and filecount
                    }
                    printf("%-15s%-15d\n",sub_temp->filename,sub_temp->word_count);
                    sub_temp=sub_temp->sub_link;
                }
                main_temp=main_temp->main_link;
            }
        }
    }
    printf("\n");
}