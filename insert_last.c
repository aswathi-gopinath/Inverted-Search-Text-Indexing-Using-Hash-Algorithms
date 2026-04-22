#include"header.h"

int insert_at_last(Slist **head, char* data)
{
    Slist *node = malloc(sizeof(Slist));
    if(node == NULL) return FAILURE;
    node->data = malloc(strlen(data)+1);
    strcpy(node->data,data);
    node->link = NULL;
    
    //check for list_empty
    if(*head == NULL)
    {
        *head = node;
        return SUCCESS;
    }
    
    //list is non_empty
    //traverse upto last node
    Slist *temp = *head;
    while(temp->link != NULL)
    {
        temp = temp->link;
    }
    temp->link = node;
    return SUCCESS;
}