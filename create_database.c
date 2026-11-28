#include "header.h"

static int file_is_exits(hash *HT, char *file_name)
{
       Main_node *temp_m;
       Sub_node *temp_s;
       for(int i=0;i<27;i++)
       {
              temp_m = HT[i].H_link;
              while(temp_m != NULL)
              {
                     temp_s=temp_m->sub_link;

                     while(temp_s != NULL)
                     {
                            if(strcmp(temp_s->f_name,file_name)==0)
                            {
                                   return SUCCESS;
                            }
                            temp_s=temp_s->sub_link;
                     }
                     temp_m=temp_m->main_link;
              }
       }
       return FAILURE;
}

void create_database(hash  *HT, F_node *head)
{
       F_node *temp =head;
       FILE   *fp;

       char word[26];
       int index;

       while(temp != NULL)
       {
              if(file_is_exits(HT, temp->f_name)==SUCCESS)
              {
                     printf("%s -> Database already created\n",temp->f_name);
                     temp=temp->link;
                     continue;

              }
              fp=fopen(temp->f_name,"r");

              if(fp==NULL)
              {
                     printf("Error :"RED" %s "RESET"  unable to open this file.\n",temp->f_name);
                     temp=temp->link;
                     continue;
              }

              while(fscanf(fp, "%25s" ,word)==1)
              {
                     /* Main Node does not exist*/
                     index = get_index(word);

                    if(index < 0 || index >= 27)
                    {
                        printf("Invalid index: %d\n", index);
                        fclose(fp);
                         return;
                     }

                     if(HT[index].H_link==NULL)
                     {
                            Main_node *m_new = malloc(sizeof(Main_node));
                            if(m_new == NULL)
                            {
                                   fclose(fp);
                                   return ;
                            } 
                            m_new->file_count=1;
                            strcpy(m_new->word,word);
                            m_new->main_link=NULL;

                            Sub_node *s_new=malloc(sizeof(Sub_node));
                            if(s_new == NULL)
                            {      
                                   free(m_new);
                                   fclose(fp);
                                   return ;
                            }
                            s_new->word_count=1;
                            strcpy(s_new->f_name,temp->f_name);
                            s_new->sub_link=NULL;

                            m_new->sub_link=s_new;

                            HT[index].H_link=m_new;

                     }
                     else
                     {
                            Main_node *temp_m =HT[index].H_link;
                            Main_node *prev = NULL;
                            /*Search main node*/
                            while (temp_m != NULL)
                            {
                                  if(strcmp(temp_m->word,word)==0)
                                  {
                                     Sub_node *temp_s=temp_m->sub_link;

                                     /*Search filename*/
                                     while(temp_s != NULL)
                                     {      
                                          /*Same word in same file*/
                                          if(strcmp(temp_s->f_name,temp->f_name)==0)
                                          {
                                               temp_s->word_count++;
                                                 break;
                                          }
                                          temp_s=temp_s->sub_link;

                                     }
                                    
                                     /*Same word but new file*/
                                     if(temp_s == NULL)
                                     {
                                         Sub_node *s_new = malloc(sizeof(Sub_node));
                                         if(s_new == NULL)
                                         {
                                            fclose(fp);
                                            return;
                                         }
                                         s_new->word_count=1;
                                         strcpy(s_new->f_name,temp->f_name);
                                         s_new->sub_link=NULL;

                                         temp_s=temp_m->sub_link;
                                         while(temp_s->sub_link != NULL)
                                         {
                                            temp_s=temp_s->sub_link;
                                         }
                                         temp_s->sub_link=s_new;

                                         temp_m->file_count++;
                                     }
                                     break;
                                  }

                                  prev=temp_m;
                                  temp_m=temp_m->main_link;
                                  
                            }
                            /* Word not present in main node*/
                            if(temp_m==NULL)
                            {
                                   Main_node *m_new=malloc(sizeof(Main_node));
                                   if(m_new == NULL)
                                   {
                                          fclose(fp);
                                          return;
                                   }
                                   strcpy(m_new->word,word);
                                   m_new->file_count=1;
                                   m_new->main_link=NULL;

                                   Sub_node *s_new=malloc(sizeof(Sub_node));

                                   if(s_new==NULL)
                                   {     
                                         free(m_new);
                                         fclose(fp);
                                         return ;
                                   }
                                   s_new->word_count=1;
                                   strcpy(s_new->f_name,temp->f_name);
                                   s_new->sub_link=NULL;

                                   m_new->sub_link=s_new;
                                   prev->main_link=m_new;
                            }
                     }

              }
              fclose(fp);
              printf("%s: "GREEN "File Database created successfully\n" RESET,temp->f_name);
              temp=temp->link;
       }
}
int get_index(char *word)
{
       if(word[0]>='a' && word[0]<='z')
       {
              return word[0]-'a';
       }
       if(word[0]>='A' && word[0]<='Z')
       {
              return word[0]-'A';
       }

       return 26;
}
