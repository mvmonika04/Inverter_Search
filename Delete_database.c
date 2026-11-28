#include"header.h"

void delete_database(hash *HT)
{
    int i;
    Main_node *temp_m;
    Main_node *next_m;

    Sub_node *temp_s;
    Sub_node *next_s;

    for(i=0;i<27;i++)
    {
        temp_m=HT[i].H_link;

        
            while(temp_m != NULL)
            {
                 temp_s = temp_m ->sub_link;

                 //Delete all subnodes
                 while (temp_s != NULL)
                 {
                    next_s = temp_s->sub_link;
                    free(temp_s);
                    temp_s= next_s;
                 }

                 // Store next main node
                 next_m = temp_m->main_link;

                 //Delete main node
                 free(temp_m);
                 temp_m=temp_m->main_link;
                 
            }
        // Reset hash table    
        HT[i].H_link =NULL;
        
    }
    printf("Database deleted successfully\n");
}