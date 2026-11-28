#include"header.h"
void display_database(hash *HT)
{    
   if(HT->H_link==NULL)
   {
        printf(RED"Database is empty!\n"RESET);
        return;
   }
   else
   {
    int i;
    Main_node *temp_m;
    Sub_node *temp_s;
    printf(GREEN"\nDisplaying Database Successfully"RESET);
    printf("\n============================================================================\n");
    printf("                          Inveted Search Database                                   ");
    printf("\n============================================================================\n");
    printf("\n%-8s %-15s %-12s %-20s %-8s\n","Index","Word","File Count","File Name","Word Count");
    printf("______________________________________________________________________________\n");

    for(int i=0;i<27;i++)
    {
         temp_m = HT[i].H_link;
       while (temp_m != NULL)
       {
          temp_s = temp_m->sub_link;
         while(temp_s !=NULL)
         {
            printf("\n%-8d %-15s %-12d %-20s %-12d\n", HT[i].index,temp_m->word,temp_m->file_count,temp_s->f_name,temp_s->word_count);
             temp_s=temp_s->sub_link;
         }
         temp_m= temp_m->main_link;
      }
   
    }
   } 
 printf("\n=========================================================================\n");
}