#include "header.h"
int validation(int argc, char *argv[],F_node **head)
{   
    if(argc <=1)
    {
        return FAILURE;
    }
    int i=1;
    FILE *fp;
    char *exten;
    while(argv[i] != NULL)
    {   
        /*check .txt*/
        exten=strrchr(argv[i],'.');

        if(exten == NULL || strcmp(exten,".txt") != 0 )
        {
            printf("Error: "RED"%s "RESET" Invalid! file name should be .txt extention.\n",argv[i]);
            i++;
            continue;
        }

        /*Chack dublicate*/
        if(is_duplicate(*head,argv[i])==SUCCESS)
        {
            printf("%s -> Duplicate file\n",argv[i]);
            i++;
            continue;
        }
        /*Check file exists*/
        fp=fopen(argv[i],"r");
        if(fp==NULL)
        {
            printf("%s--> File does not exist\n",argv[i]);
            i++;
            continue;
        }
        /*Check empty file */
        fseek(fp,0,SEEK_END);
        if(ftell(fp)==0)
        {
            printf("%s-> File is empty\n",argv[i]);
            fclose(fp);
            i++;
            continue;
        }
        fclose(fp);
        /*store valid file*/
        if(insert_last(head,argv[i])==SUCCESS)
        {
            printf("%s -> "GREEN "File stored Successfully."RESET"\n",argv[i]);
        }
        else
        {
            printf(RED "\nError:File stored Failure!\n" RESET);
        }
       i++;
    }
}
int is_duplicate(F_node *head, char *file_name)
{
    F_node *temp = head;
    while(temp != NULL)
    {
        if(strcmp(temp->f_name,file_name)==0)
        {
            return SUCCESS;
        }
        temp=temp->link;
    }
    return FAILURE;
}
int insert_last(F_node **head,char *file_name)
{
    F_node *new=malloc(sizeof(F_node));
    if(new==NULL)
    {
        return FAILURE;
    }
    strcpy(new->f_name,file_name);
    new->link=NULL;

    if(*head == NULL)
    {
        *head=new;
        return SUCCESS;
    }
    F_node *temp=*head;
    while(temp->link!= NULL)
    {
        temp=temp->link;
    }
    temp->link=new;
    return SUCCESS;
}
int print_filename(F_node *head)
{
    F_node *temp=head;
    if(temp==NULL)
    {
        printf("head -> NULL");
        return FAILURE;
    }

    printf("head -> ");
    while(temp != NULL)
    {
        printf("%s ->",temp->f_name);
        temp=temp->link;
    }
    printf("NULL\n");

    return SUCCESS;
}