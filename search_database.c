#include"header.h"

int search_dB(hash_t *arr, int size)
{
    printf("Enter the data : ");
    int index, space;
    int length = 3;
    int i = 0;
    char *input = malloc(length);
    if(input == NULL)
    {
        return 0;
    }
    int ch;
    do{
        ch = getchar();
    } while (ch == '\n' || ch == ' ');

    input[i++] = ch;
    while(((ch = getchar()) !=   EOF) && ch != '\n')
    {
        if(i == length-1)
        {
            length = length * 2;
            char *temp = realloc(input, length);
            if(temp == NULL)
            {
                free(input);
                return FAILURE;
            }
            input = temp;
        }
        input[i++] = ch;
    }
    input[i] = '\0';
    if (i == 0)  // empty input
    {
        free(input);
        return FAILURE;
    }
    index = tolower(input[0]) - 'a';
    if(arr[index].link == NULL)
        return FAILURE;
    Nmain *temp = arr[index].link;
    while(temp != NULL)
    {
        if(strcasecmp(temp->curr_word, input) == 0)
        {
            sub *temp1 = temp->sub_link;
            space = printf("Index No : %d, Word : %s, File count : %d file, ", index, temp->curr_word,temp->fc_count);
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
            free(input);
            return SUCCESS;
        }
        temp = temp->link;
    }
    free(input);
    return FAILURE;
}