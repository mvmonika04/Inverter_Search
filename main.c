#include "header.h"

int main(int argc, char *argv[])
{   
        F_node *head=NULL;
        Main_node *head_m=NULL;
        hash HT[27];
    /*CLA validation*/
   
   if(validation(argc,argv, &head)==FAILURE)
   {
      printf(RED "Error:File validation failed\n" RESET);
   }
  
    FILE *file=fopen(argv[1],"r");
    if(file == NULL)
    {
            return -1;
    }

    /*Initialize hash table*/
    for(int i=0; i<27; i++)
    {
        HT[i].index= i;
        HT[i].H_link=NULL;
    }
    int option ;
    char option2;
    char key[26];
    char key2;
    int create_flag=0;
    int update_flag=0;
    do
    {
        printf("\n============================================================\n");
        printf("             Inverter Search Menu                              ");
        printf("\n============================================================\n");
        printf("\n      1.Create Database\n");
        printf("\n      2.Display Database\n");
        printf("\n      3.Srearch Word\n");
        printf("\n      4.Save Database\n");
        printf("\n      5.Update Database\n");
        printf("\n      6.Delete Database\n");
        printf("\n      7.Exit\n");
        printf("\n===========================================================\n");


        printf("Enter your option:");
        scanf("%d",&option);
        printf("============================================================\n");
        switch(option)
        {
            case 1:
                   if(create_flag==1)
                   {
                        printf("INFO : Database already created\n");
                   }
                   else
                   {
                      create_database(HT, head);
                      printf("INFO : Database creation completed\n");
                   }  
                   break;
            case 2:
                   display_database(HT);
                   break;
            case 3:
                   printf("Enter the word you want to search:");
                   scanf("%24s",key);
                   search_word(HT, key);
                   break;
            case 4:
                    save_database(HT);
                    break;
            case 5: 
                   if(update_flag == 1)
                   {
                        printf("INFO : Dataase already updatd\n");
                   }
                   else
                   {
                      if(update_database(HT,&head) == SUCCESS)
                      {
                          update_flag=1;
                          create_flag=1;

                          printf("\nUpdated file list:\n");
                          print_filename(head);
                      }
                    
                   } 
                   break;
            case 6:
                    
                     printf("Do you really want to delete database [y/n]:");
                     scanf(" %c",&key2);
                     switch (key2)
                     {
                       case 'y':
                                 delete_database(HT);
                                 break;
                        case 'n':
                                 return 0;
                           
                      default:
                                printf("Enter valid character 'y' (or) 'n'\n");
                     }
                    
                    break;
            default:
                    printf("Error : enter valid operation.\n");   
                    break;                                                  
        }
        do
        {
            printf("\nDo you want to continue [y/n] ? :");
            scanf(" %c",&option2);

            int ch;
            while((ch=getchar()) != '\n' && ch != EOF);
            if(option2 != 'y' && option2 != 'Y' && option2 != 'n' && option2 != 'N')
            {
                printf("Invalid option. Enter [Y/N].");
            }
        } while (option2 != 'y' && option2 != 'Y' && option2 != 'n' && option2 != 'N');
        

    } while(option2 == 'y' || option2=='Y');
    
    fclose(file);
    
    return 0;

}