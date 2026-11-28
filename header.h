
#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define GREEN "\033[32m"
#define RED   "\033[31m"
#define RESET "\033[0m"
#define SUCCESS 1
#define FAILURE -1

//file node creation
typedef struct file
{
    char f_name[20];
    struct file *link;
    
}F_node;

//Sub Node
typedef struct sub
{   
    int word_count;
    char f_name[20];
    struct sub *sub_link;
}Sub_node;

//Main Node
typedef struct main
{
     int file_count;
     char word[25];
     Sub_node *sub_link;
     struct main *main_link;

}Main_node;

//HASH Node
typedef struct hashtable
{
    int index;
    Main_node *H_link;
}hash;

//function Protocols
/*Command line arguments Validation*/
int is_duplicate(F_node *head, char *file_name);
int insert_last(F_node **head,char *file_name);
int print_filename(F_node *head);
int validation(int argc,char *argv[],F_node **head);


/*creating database*/
void create_database(hash *HT,F_node *head);
int get_index(char *word);

/*display database*/
void display_database(hash *HT);

/*Search Word*/
void search_word(hash *HT, char *key);

/*Save Database*/
void save_database(hash *HT);

/*update database*/
int update_database(hash *HT, F_node **head);


/*delete database*/
void delete_database(hash *HT);


#endif