#include"header.h"
void create_HT(hash_t *arr, int size)
{
    int i;
    for(i = 0; i < size; i++)
    {
        arr[i].index = i;
        arr[i].link = NULL;
    }
}