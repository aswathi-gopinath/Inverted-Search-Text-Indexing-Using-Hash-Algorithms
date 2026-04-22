#include"header.h"
int create_database(Slist *head, hash_t *arr)
{
    int index;
    while(head != NULL)
    {
        FILE *fp  = fopen(head->data, "r");
        if(fp == NULL) return FAILURE;
        int ch;
        while(1)
        {
            int flag = 0, flag1 = 0;
            int size = 1024;
            char *word = malloc(size);
            if (word == NULL)
            {
                fclose(fp);
                return FAILURE;
            }
            int i = 0;
            ch = fgetc(fp);
            if(ch == EOF) 
            {
                free(word);
                break;
            }
            while (ch == ' ' || ch == '\n' || ch == '\t')
            {
                ch = fgetc(fp);
                if (ch == EOF)
                break;
            }
            if(ch == EOF)
            {
                free(word);
                break;
            }
            while((ch != EOF) && ch != ' ' &&  ch != '\n' && ch != '\t')
            {
                if(i == size - 1)
                {
                    size = size * 2;
                    char *word_temp = realloc(word, size);
                    if(word_temp == NULL)
                    {
                        free(word);
                        fclose(fp);
                        return 0;
                    }
                    word = word_temp;
                    //free(word_temp);
                }
                word[i++] = ch;
                ch = fgetc(fp);
            }
            word[i] = '\0';
            if((word[0] >= 'a' && word[0]<= 'z') || (word[0] >= 'A' && word[0]<= 'Z'))
                index = tolower(word[0]) - 'a';
            else
                index = 26;
            if(arr[index].link == NULL)
            {
                Nmain *m = malloc(sizeof(Nmain));
                if(m == NULL)
                {
                    free(word);
                    fclose(fp); 
                    return FAILURE;
                }
                sub *s   = malloc(sizeof(sub));
                if(s == NULL) 
                {
                    free(word);
                    fclose(fp); 
                    return FAILURE;
                }
                m->fc_count = 1;
                m->curr_word = malloc(strlen(word)+ 1);
                strcpy(m->curr_word, word);
                m->sub_link = s;
                m->link = NULL;
                s->wc_count = 1;
                s->file = malloc(strlen(head->data)+1);
                strcpy(s->file, head->data);
                s->link = NULL;
                arr[index].link = m;
            }
            else
            {
                Nmain *temp = arr[index].link;
                Nmain *prev = NULL;
                while(temp != NULL)
                {
                    prev = temp;
                    //if word is same
                    if(strcasecmp(temp->curr_word, word) == 0)
                    {
                        flag = 1;
                        //check filename is same or diff
                        //traverse sub node;
                        sub *temp1 = temp->sub_link;
                        sub *prev1 = NULL;
                        while(temp1 != NULL)
                        {
                            prev1 = temp1;
                            //filename same and word same
                            if(strcmp(temp1->file, head->data) == 0)
                            {
                                temp1->wc_count++;
                                flag1 = 1;
                                break;
                            }
                            temp1 = temp1->link;
                        }
                        //filename is diff and word same
                        if(flag1 == 0)
                        {
                            temp->fc_count++;
                            sub *s1 = malloc(sizeof(sub));
                            if(s1 == NULL)
                            {
                                free(word);
                                fclose(fp); 
                                return FAILURE;
                            }
                            s1->wc_count = 1;
                            s1->file = malloc(strlen(head->data) + 1);
                            strcpy(s1->file, head->data);
                            s1->link = NULL;
                            if(prev1 != NULL)
                                prev1->link = s1;
                            else temp->sub_link = s1;
                        }
                        break;
                    }
                    temp = temp->link;
                }
                // word is diff, file same or diff
                if(flag == 0)
                {
                    Nmain *m1 = malloc(sizeof(Nmain));
                    if(m1 == NULL) 
                    {
                        free(word);
                        fclose(fp); 
                        return FAILURE;
                    }
                    if (prev == NULL)
                        arr[index].link = m1;
                    else
                        prev->link = m1;
                    m1->fc_count = 1;
                    m1->curr_word = malloc(strlen(word) + 1);
                    strcpy(m1->curr_word, word);
                    m1->link = NULL;
                    sub *s2 = malloc(sizeof(sub));
                    if(s2 == NULL) 
                    {
                        free(word);
                        fclose(fp); 
                        return FAILURE;
                    }
                    m1->sub_link = s2;
                    s2->wc_count = 1;
                    s2->file = malloc(strlen(head->data) + 1);
                    strcpy(s2->file, head->data);
                    s2->link = NULL;
                }
            }
            free(word);
        }
        head = head->link;
        fclose(fp);
    }
    return SUCCESS;
}