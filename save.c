#include "inverted.h"
void save_database(M_node *HT[]) {
    char backup[300]; 
    printf(BG_CYAN"Enter the file name to save database: "RESET);
    scanf("%s", backup); 

    //validation for file .txt extension
    if (strstr(backup, ".txt") == NULL || strcmp(strstr(backup, ".txt"), ".txt") != 0) 
    {
        printf(RED"File is having no extension\n"RESET);
        return;
    }

    FILE *fp = fopen(backup, "w");
    fprintf(fp,"#index;word;file_count;file_name;word_count;#\n");
    for (int i = 0; i < 27; i++) 
    {
        if (HT[i] != NULL) {
            M_node *Mtemp = HT[i];
            while (Mtemp) 
            {
                fprintf(fp, "#%d;%s;%d;", i, Mtemp->word, Mtemp->file_count);
                S_node *Stemp = Mtemp->sub_link;
                while (Stemp) 
                {
                    fprintf(fp, "%s;%d;", Stemp->filename, Stemp->word_count);
                    Stemp = Stemp->sub_link;
                }
                fprintf(fp, "#\n");
                Mtemp = Mtemp->main_link;
            }
        }
    }
    
    printf(GREEN"Database Saved Successfully\n"RESET);
    fclose(fp); //close the file
}