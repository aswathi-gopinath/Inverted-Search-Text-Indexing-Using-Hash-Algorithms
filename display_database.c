#include"header.h"

void display_db(hash_t *arr, int size)
{
    int space;
    int i , j;
    for(i = 0; i < size; i++)
    {
        if(arr[i].link == NULL)
            continue;
        Nmain *temp = arr[i].link;
        while(temp != NULL)
        {
            sub *temp1 = temp->sub_link;
            space = printf("Index No : %d, Word : %s, File count : %d file, ", i, temp->curr_word,temp->fc_count);
            printf(" Filename : %s, ", temp1->file);
            printf("Word_count : %d time\n", temp1->wc_count);
            space = space + 12;
            if(temp->fc_count > 1)
            {
                temp1 = temp1->link;
                while(temp1 != NULL)
                {
                    printf("%*s%s Word count : %d time\n", space, " ", temp1->file, temp1->wc_count);
                    temp1 = temp1->link;
                }
            }
            temp = temp->link;
        }
    }
}