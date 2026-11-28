#include "header.h"

int get_index_word(char *key)
{
       if(key[0]>='a' &&  key[0]<='z')
       {
              return key[0]-'a';
       }
       if(key[0]>='A' && key[0]<='Z')
       {
              return key[0]-'A';
       }

       return 26;

}
void search_word(hash *HT, char *key)
{     
      int index=get_index_word(key);
      if(index <0 || 27 <= index )
      {
          printf("Key word index is Invalid");
          return ;
      }
      else if(HT[index].H_link == NULL)
      {
          printf("Given word not found");
          return ;
      }
      else
      {      
             int found;
             Main_node *temp_m = HT[index].H_link;
             Sub_node *temp_s;
             while(temp_m != NULL)
             {     
                   found=0;
                   if(strcmp(temp_m->word,key)==0)
                   {  
                      printf(GREEN"Entered Word find successfully.\n"RESET);
                      found=1;
                      temp_s = temp_m->sub_link;
                      while(temp_s !=NULL)
                      {
                          printf("_____________________________________________________________________________________\n");
                          printf("%-8s %-15s %-12s %-20s %-8s\n","Index","Word","File Count","File Name","Word Count");
                          printf("____________________________________________________________________________________\n");

                          printf("\n%-8d %-15s %-12d %-20s %-8d\n", HT[index].index,temp_m->word,temp_m->file_count,temp_s->f_name,temp_s->word_count);
                          printf("____________________________________________________________________________________\n");

                          temp_s=temp_s->sub_link;
                      }
                      break;
                   }  
                  temp_m= temp_m->main_link;
                   
             }

             if(!found)
             {
                   printf(RED" Sorry! word \"%s\" is not found\n"RESET,key);
             }
      }
}