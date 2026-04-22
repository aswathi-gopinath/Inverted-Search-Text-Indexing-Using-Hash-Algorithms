#include"header.h"

int update_database(hash_t *arr, int size, Slist *head)
{
    char filename[100];
    printf("Enter the filename : ");
    scanf("%s", filename);

    FILE *fp;
    fp = fopen(filename, "r");
    if(fp == NULL)
    {
        printf("Error : database need to get created and saved first\n");
        return FAILURE;
    }
    int flag = 0;
    char ch;

    if ((ch = fgetc(fp)) == '#')
    {
        while ((ch = fgetc(fp)) != EOF)
        {
            if (ch == '#')
            {
                ch = fgetc(fp);
                if (ch == '\n' || ch == EOF)
                {
                    flag = 1;
                    break;
                }
            }
        }

        if (flag == 0)
        {
            fclose(fp);
            return FAILURE;
        }
    }
    else
    {
        printf("Error : Input file is not the database file\n");
        fclose(fp);
        return FAILURE;
    }
    rewind(fp);
    int index;
    while((ch = fgetc(fp)) != EOF)
    {
        if(ch != '#')
            continue;
        fscanf(fp,"%d;", &index);
        if (index < 0 || index >= size)
        {
            printf("Error : Invalid index %d in database file\n", index);
            fclose(fp);
            return FAILURE;
        }
        Nmain *new = malloc(sizeof(Nmain));
        if (new == NULL)
        {
            fclose(fp);
            return FAILURE;
        }

        int start, end, bytes;
        start = ftell(fp);
        while((ch = getc(fp)) != EOF && ch != ';');
        end = ftell(fp);
        bytes = end - start;
        fseek(fp, -bytes, SEEK_CUR);
        new->curr_word = malloc(bytes + 1);
        fread(new->curr_word, 1, bytes - 1, fp);
        new->curr_word[bytes - 1] = '\0';
        fgetc(fp); 

        fscanf(fp,"%d;",&new->fc_count);
        new->sub_link = NULL;
        new->link = NULL;
        if(arr[index].link == NULL)
        {
            arr[index].link = new;
        }
        else
        {
            Nmain *temp = arr[index].link;
            Nmain *prev = NULL;
            while(temp != NULL)
            {
                prev = temp;
                temp = temp->link;
            }
            prev->link = new;
        }
        int j;
        for(j = 0; j < new->fc_count; j++)
        {
            sub *temp1 = malloc(sizeof(sub));
            if (temp1 == NULL)
            {
                fclose(fp);
                return FAILURE;
            }
            if(j == 0)
            {
                new->sub_link = temp1;
            }
            else
            {
                sub *temp2 = new->sub_link;
                sub *prev1 = NULL;
                while(temp2 != NULL)
                {
                    prev1 = temp2;
                    temp2 = temp2->link;
                }
                prev1->link = temp1;
            }

            start = ftell(fp);
            while((ch = getc(fp)) != EOF && ch != ';');
            end = ftell(fp);
            bytes = end - start;
            fseek(fp, -bytes , SEEK_CUR);
            temp1->file = malloc(bytes + 1);
            fread(temp1->file, 1, bytes-1, fp);
            temp1->file[bytes-1] = '\0';
            fgetc(fp); 

            fscanf(fp, "%d;", &temp1->wc_count);
            temp1->link = NULL;
        }
        fgetc(fp); 
    }
    fclose(fp);
    return SUCCESS;
}
