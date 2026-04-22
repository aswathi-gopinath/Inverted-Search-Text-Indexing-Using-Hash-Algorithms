#ifndef HASH_H
#define HASH_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define SUCCESS 0
#define FAILURE -1

typedef struct list_node
{
    char *data;
    struct list_node *link;
}Slist;

typedef struct sub_node
{
    int wc_count;
    char *file;
    struct sub_node *link;
}sub;

typedef struct main_node
{
    int fc_count;
    char *curr_word;
    sub * sub_link;
    struct main_node *link;
}Nmain;

typedef struct node
{
    int index;
    struct main_node *link;
}hash_t;

void create_HT(hash_t *, int);
int validate(char *filename, Slist *head);
int compare(Slist *head, char *filename);
int insert_at_last(Slist **head, char* data);
void print_list(Slist *head);
int create_database(Slist *head, hash_t *arr);
void display_db(hash_t *arr, int size);
int search_dB(hash_t *arr, int size);
int save_database(hash_t *arr, int size, Slist *head);
int update_database(hash_t *arr, int size, Slist *head);
int new_validate(Slist **head);
int compare_database_file(char *filename);
#endif