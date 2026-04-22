#include"header.h"
#include<stdio.h>
#include<stdlib.h>

int main(int argc, char*argv[])
{
    int option;
    int size = 27;
    hash_t arr[size];

    int i;
    Slist *head = NULL;
    for(i = 1; i < argc; i++)
    {
        if(validate(argv[i], head) == SUCCESS)
        {
            if(insert_at_last(&head, argv[i]) == FAILURE)
            {
                printf("Insertion failure\n");
                return 0;
            }
        }
    }
    create_HT(arr, size); // create the hash table first
    int create_count = 0;
    int update_count = 0;
    int save_count = 0;
    do
    {
        printf("1.Create Database\n2.Display Database\n3.Search Database\n4.Update Database\n5.Save Database\n6.Exit\n");
        printf("Enter the option : ");
        scanf("%d", &option);
        switch(option)
        {
            case 1 :
                if(create_count >= 1)
                {
                    printf("Database already created\n");
                    break;
                }
                if(new_validate(&head) == FAILURE)
                {
                    printf("Error : Passed file is a database file\n");
                    break;
                }
                //create database
                if(create_database(head, arr) == SUCCESS)
                {
                    create_count++;
                }
                break;
            case 2:
                if(create_count == 0 && update_count == 0)
                {
                    printf("ERROR: Database not created yet.\n");
                    break;
                }
                display_db(arr, size);
                break;
            case 3 :
                if(create_count == 0)
                {
                    printf("ERROR: Database not created yet.\n");
                    break;
                }
                if(search_dB(arr, size) == FAILURE)
                    printf("Data not found\n");
                break;
            case 4:
                if(update_count >= 1)
                {
                    printf("Database already updated\n");
                    break;
                }
                if(update_database(arr, size, head) == FAILURE)
                    printf("Update failed\n");
                else
                {
                    update_count++;
                }
                break;
            case 5 :
                if(create_count == 0)
                {
                    printf("ERROR: Database not created yet.\n");
                    break;
                }
                if(save_database(arr, size, head) == FAILURE)
                {
                    printf("Error : Database not saved\n");
                    break;
                }
                printf("Saved succesfull\n");
                save_count++;
                break;
            case 6 :
                printf("Exit\n");
                break;
            default : break;
        }
    }while(option != 6);
}

int validate(char *filename, Slist *head)
{
    if(strstr(filename,".txt") != NULL)
    {
        FILE *fp = fopen(filename, "r");
        if(fp == NULL)
        {
            perror("ERROR \n");
            return FAILURE;
        }
        else
        {
            fseek(fp, 0, SEEK_END);
            if(ftell(fp) != 0)
            {
                if(head == NULL)
                {
                    fclose(fp);
                    return SUCCESS;
                }
                else
                {
                    if(compare(head, filename) == SUCCESS)
                    {
                        printf("Duplicate file passed\n");
                        fclose(fp);
                        return FAILURE;
                    }
                    else
                    {
                        fclose(fp);
                        return SUCCESS;
                    }
                }
            }
            else
            {
                printf("File passes is empty\n");
                return FAILURE;
            }
        }
    }
    else
    {
        printf("pass a .txt file\n");
        return FAILURE;
    }
}

int compare(Slist *head, char *filename)
{
    while(head != NULL)
    {
        if(strcmp(filename, head->data) == 0)
            return SUCCESS;
        head = head->link;
    }
    return FAILURE;
}
int new_validate(Slist **head)
{
    if(*head == NULL) return FAILURE;
    if(compare_database_file((*head)->data) == SUCCESS)
    {
        Slist *temp = *head;
        *head = (*head)->link;
        free(temp);
        if(*head == NULL) return FAILURE;
        return SUCCESS;
    }
    Slist *temp = *head;
    Slist *prev = NULL;
    while(temp->link != NULL)
    {
        if(compare_database_file(temp->link->data) == SUCCESS)
        {
            prev = temp->link->link;
            free(temp->link);
            temp->link = prev;
            continue;
        }
        temp = temp->link;
    }
    return SUCCESS;//files are not database
}
    
int compare_database_file(char *filename)
{
    char ch;
    FILE *fp;
    fp = fopen(filename,"r");
    if (fp == NULL)
        return FAILURE;
    if ((ch = fgetc(fp)) == '#')
    {
        while ((ch = fgetc(fp)) != EOF)
        {
            if (ch == '#')
            {
                ch = fgetc(fp);
                if (ch == '\n' || ch == EOF)
                {
                    fclose(fp);
                    return SUCCESS;
                }
            }
        }
    }
    fclose(fp);
    return FAILURE;
}