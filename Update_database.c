#include "header.h"

#define HASH_SIZE 27

/* Free the complete hash table */
static void free_hash_table(hash *HT)
{
    int i;

    Main_node *m_temp;
    Main_node *m_next;
    Sub_node *s_temp;
    Sub_node *s_next;

    for (i = 0; i < HASH_SIZE; i++)
    {
        m_temp = HT[i].H_link;

        while (m_temp != NULL)
        {
            s_temp = m_temp->sub_link;

            while (s_temp != NULL)
            {
                s_next = s_temp->sub_link;
                free(s_temp);
                s_temp = s_next;
            }

            m_next = m_temp->main_link;
            free(m_temp);
            m_temp = m_next;
        }

        HT[i].H_link = NULL;
        HT[i].index = i;
    }
}

/* Free file linked list */
static void free_file_list(F_node *head)
{
    F_node *temp;

    while (head != NULL)
    {
        temp = head;
        head = head->link;
        free(temp);
    }
}

/* Check whether filename exists in database */
static int file_in_database(hash *HT, char *filename)
{
    int i;

    Main_node *m_temp;
    Sub_node *s_temp;

    for (i = 0; i < HASH_SIZE; i++)
    {
        m_temp = HT[i].H_link;

        while (m_temp != NULL)
        {
            s_temp = m_temp->sub_link;

            while (s_temp != NULL)
            {
                if (strcmp(s_temp->f_name, filename) == 0)
                {
                    return SUCCESS;
                }

                s_temp = s_temp->sub_link;
            }

            m_temp = m_temp->main_link;
        }
    }

    return FAILURE;
}

/* Check duplicate filename in new file list */
static int file_in_list(F_node *head, char *filename)
{
    while (head != NULL)
    {
        if (strcmp(head->f_name, filename) == 0)
            return SUCCESS;

        head = head->link;
    }

    return FAILURE;
}

/* Insert filename into new file list */
static int append_file(F_node **head, char *filename)
{
    F_node *new_node;
    F_node *temp;

    new_node = malloc(sizeof(F_node));

    if (new_node == NULL)
        return FAILURE;

    strcpy(new_node->f_name, filename);
    new_node->link = NULL;

    if (*head == NULL)
    {
        *head = new_node;
        return SUCCESS;
    }

    temp = *head;

    while (temp->link != NULL)
    {
        temp = temp->link;
    }

    temp->link = new_node;

    return SUCCESS;
}

/* Restore database from backup file */
static int restore_database(FILE *fp, hash *HT)
{
    int index;
    int file_count;
    int word_count;
    int ch;
    int i;

    char word[25];
    char filename[20];

    Main_node *m_new;
    Main_node **m_tail;

    Sub_node *s_new;
    Sub_node **s_tail;

    /* Initialize temporary hash table */
    for (i = 0; i < HASH_SIZE; i++)
    {
        HT[i].index = i;
        HT[i].H_link = NULL;
    }

    while (1)
    {
        /* Skip whitespace */
        ch = fgetc(fp);

        while (ch != EOF && isspace((unsigned char)ch))
        {
            ch = fgetc(fp);
        }

        if (ch == EOF)
            break;

        /* Every record must start with # */
        if (ch != '#')
            return FAILURE;

        ungetc(ch, fp);

        /* Read index, word and file count */
        if (fscanf(fp, "#%d ,%24[^, ] ,%d",
                   &index, word, &file_count) != 3)
        {
            return FAILURE;
        }

        /* Validate backup data */
        if (index < 0 || index >= HASH_SIZE ||
            file_count < 0 || file_count > 100000)
        {
            return FAILURE;
        }

        /* Create main node */
        m_new = malloc(sizeof(Main_node));

        if (m_new == NULL)
            return FAILURE;

        strcpy(m_new->word, word);

        m_new->file_count = file_count;
        m_new->sub_link = NULL;
        m_new->main_link = NULL;

        s_tail = &m_new->sub_link;

        /* Restore subnodes */
        for (i = 0; i < file_count; i++)
        {
            if (fscanf(fp, ",%19[^,],%d",
                       filename, &word_count) != 2)
            {
                /* Free partially created main node */
                s_new = m_new->sub_link;

                while (s_new != NULL)
                {
                    Sub_node *next = s_new->sub_link;
                    free(s_new);
                    s_new = next;
                }

                free(m_new);
                return FAILURE;
            }

            if (word_count < 0)
            {
                s_new = m_new->sub_link;

                while (s_new != NULL)
                {
                    Sub_node *next = s_new->sub_link;
                    free(s_new);
                    s_new = next;
                }

                free(m_new);
                return FAILURE;
            }

            s_new = malloc(sizeof(Sub_node));

            if (s_new == NULL)
            {
                Sub_node *temp = m_new->sub_link;

                while (temp != NULL)
                {
                    Sub_node *next = temp->sub_link;
                    free(temp);
                    temp = next;
                }

                free(m_new);
                return FAILURE;
            }

            strcpy(s_new->f_name, filename);

            s_new->word_count = word_count;
            s_new->sub_link = NULL;

            *s_tail = s_new;
            s_tail = &s_new->sub_link;
        }

        /* Check record ending */
        if (fgetc(fp) != '#')
        {
            Sub_node *temp = m_new->sub_link;

            while (temp != NULL)
            {
                Sub_node *next = temp->sub_link;
                free(temp);
                temp = next;
            }

            free(m_new);
            return FAILURE;
        }

        /* Insert main node into hash table */
        m_tail = &HT[index].H_link;

        while (*m_tail != NULL)
        {
            m_tail = &(*m_tail)->main_link;
        }

        *m_tail = m_new;
    }

    if (ferror(fp))
        return FAILURE;

    return SUCCESS;
}

/* Update database */
int update_database(hash *HT, F_node **head)
{
    char backup_file[50];
    char *ext;

    FILE *fptr;

    int i;

    F_node *temp;
    F_node *new_head = NULL;

    /* Temporary database */
    hash temp_HT[HASH_SIZE] = {0};

    if (HT == NULL || head == NULL)
        return FAILURE;

    /* Get backup filename */
    printf("Enter the backup file name: ");

    if (scanf("%49s", backup_file) != 1)
        return FAILURE;

    /* Check extension */
    ext = strrchr(backup_file, '.');

    if (ext == NULL || strcmp(ext, ".txt") != 0)
    {
        printf(RED"ERROR: "RESET" Backup file must have .txt extension\n");
        return FAILURE;
    }

    /* Open backup file */
    fptr = fopen(backup_file, "r");

    if (fptr == NULL)
    {
        printf(RED"ERROR: "RESET"Backup file does not exist\n");
        return FAILURE;
    }

    /* Restore old database */
    if (restore_database(fptr, temp_HT) == FAILURE)
    {
        printf(RED"ERROR:"RESET" Invalid backup file\n");

        fclose(fptr);
        free_hash_table(temp_HT);

        return FAILURE;
    }

    fclose(fptr);

    printf(GREEN"Database restored successfully\n"RESET);

    /* Identify only new files */
    temp = *head;

    while (temp != NULL)
    {
        if (file_in_database(temp_HT, temp->f_name) == SUCCESS)
        {
            printf("%s : "GREEN"Already updated"RESET"\n", temp->f_name);
        }
        else
        {
            printf("%s : New file\n", temp->f_name);

            if (file_in_list(new_head, temp->f_name) == FAILURE)
            {
                if (append_file(&new_head, temp->f_name) == FAILURE)
                {
                    printf(RED"ERROR:"RESET" Memory allocation failed\n");

                    free_file_list(new_head);
                    free_hash_table(temp_HT);

                    return FAILURE;
                }
            }
        }

        temp = temp->link;
    }

    /* Insert only new files into database */
    if (new_head != NULL)
    {
        create_database(temp_HT, new_head);

        printf("New files added to database successfully\n");
    }
    else
    {
        printf("INFO: No new files to update\n");
    }

    /* Replace old database with restored and updated database */
    free_hash_table(HT);

    for (i = 0; i < HASH_SIZE; i++)
    {
        HT[i] = temp_HT[i];
    }

    /* Original file list is no longer required */
    free_file_list(*head);

    /* Keep only new files in head */
    *head = new_head;

    return SUCCESS;
}