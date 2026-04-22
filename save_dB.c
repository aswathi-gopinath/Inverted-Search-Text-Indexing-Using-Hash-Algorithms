#include"header.h"

int save_database(hash_t *arr, int size, Slist * head)
{
    char input[100];
    printf("Enter the filename to be saved\n");
    scanf("%s", input);
    
    while(head != NULL)
    {
        if(strcmp(head->data, input) == 0)
        {
            printf("please enter a filename which is not an input file\n");
            return FAILURE;
        }
        head = head->link;
    }
    if(strstr(input, ".txt") != NULL)
    {
        FILE *fp ;
        fp = fopen(input, "w");
        if(fp == NULL)
        {
            perror("Error ");
            return -1;
        }
        int i;
        for(i = 0; i < size; i++)
        {
            if(arr[i].link == NULL) continue;
            Nmain *temp = arr[i].link;
            while(temp != NULL)
            {
                fprintf(fp,"#%d;%s;%d;",i, temp->curr_word,temp->fc_count);
                sub *temp1 = temp->sub_link;
                while(temp1 != NULL)
                {
                    fprintf(fp,"%s;%d;",temp1->file, temp1->wc_count);
                    temp1 = temp1->link;
                }
                fprintf(fp,"#\n");
                temp = temp->link;
            }
        }
    }
    else
    {
        printf("file should be a .txt file\n");
        return 0;
    }
}