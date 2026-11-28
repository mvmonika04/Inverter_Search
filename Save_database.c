#include "header.h"

void save_database(hash *HT)
{
      char file_n[25];
      /*Geting input backup file from user*/
      printf("\nEnter your backup file name: ");
      scanf("%25s",file_n);

      /*Backup file .txt validation*/
       char *ext = strrchr(file_n,'.');
       if(ext != NULL && strcmp(ext,".txt") != 0)
       {
            printf(RED"Error : Backup file Should be .txt extention file\n"RESET);
            return ;
       }
       /*Open Backup file*/
       FILE *fp = fopen(file_n,"w");

       /*Pointer validation*/
       if(fp == NULL)
       {
          printf(RED"Error: Failed to open backup file\n"RESET);
          return ;
       }

      /*write database into backup file*/
       Main_node *temp_m;
       Sub_node *temp_s;
       
       for(int i=0;i<27;i++)
       {
            temp_m=HT[i].H_link;
            while(temp_m != NULL)
            {
                /*print : Index, Word ,file count*/
                fprintf(fp,"#%d ,%s ,%d",HT[i].index,temp_m->word,temp_m->file_count);

                /*traverse upto sub NULL*/
                temp_s=temp_m->sub_link;
                while(temp_s != NULL)
                {
                     /*print: filename: word_count*/
                     fprintf(fp,",%s,%d",temp_s->f_name,temp_s->word_count);
                     temp_s=temp_s->sub_link;
                }

                /*Each of end main node*/
                fprintf(fp,"#\n");
                temp_m=temp_m->main_link;
            }
       }
       fclose(fp);

       printf(GREEN"Database Saved Successfully\n"RESET);
}

