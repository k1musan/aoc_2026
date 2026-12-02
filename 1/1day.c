#include <stdio.h>
#include <stdlib.h>

typedef struct arr_uniq
{
    size_t count = 0;
    int num;
} arr_uniq;

bool loadInput(int** arr_input, size_t* size, size_t* len)
{
    int input;
    while ( scanf("%d", &input) == 1 )
    {
        if ( *len == *size )
        {
            *size *= 2;
            *arr_input = (int*)realloc(*arr_input, *size * sizeof(int));
        }
        (*arr_input)[*len] = input;
        *len += 1;
    }

    if ( feof(stdin) )
        return true;

    return false;
}

int compare_ints(const void* a, const void* b)
{
    int arg1 = *(const int*)a;
    int arg2 = *(const int*)b;

    if (arg1 < arg2) return -1;
    if (arg1 > arg2) return 1;
    return 0;
}

int compare_uniq_count(const void* a, const void* b)
{
    const arr_uniq *arg1 = (const arr_uniq*)a;
    const arr_uniq *arg2 = (const arr_uniq*)b;

    if (arg1->count < arg2->count) return -1;
    if (arg1->count > arg2->count) return 1;
    return 0;
}


int main()
{
    size_t size = 1;
    int* arr_input = (int*)malloc(sizeof(int));
    size_t len = 0;
    
    if ( !loadInput(&arr_input, &size, &len) )
    {
        free(arr_input);
        printf("Nespravny vstup.\n");
        return EXIT_FAILURE;
    }
 
    qsort(arr_input, len, sizeof(int), compare_ints);
    
    arr_uniq* arr_uniq_nums = (arr_uniq*)malloc(len * sizeof(arr_uniq));

    for ( size_t i = 0; i < len; i++ )
    {
        arr_uniq_nums[i].num = 0;
        arr_uniq_nums[i].count = 0;
    }

    arr_uniq_nums[0].num = arr_input[0];
    arr_uniq_nums[0].count = 1;

    size_t count_ptr = 0;
    for ( size_t i = 1; i < len; i++ )
    {
        if ( arr_input[i] == arr_uniq_nums[count_ptr].num )
        {
            arr_uniq_nums[count_ptr].count += 1;
        }
        else
        {
            count_ptr += 1;
            arr_uniq_nums[count_ptr].num = arr_input[i];
            arr_uniq_nums[count_ptr].count += 1;
        }
    }

    qsort(arr_uniq_nums, count_ptr + 1, sizeof(arr_uniq), compare_uniq_count);

    long long res = arr_uniq_nums[count_ptr].num * 
                    arr_uniq_nums[count_ptr - 1].num * 
                    arr_uniq_nums[count_ptr - 2].num;
    printf("Result = %d %d %d = %lld \n", arr_uniq_nums[count_ptr].num, 
                                          arr_uniq_nums[count_ptr - 1].num,
                                          arr_uniq_nums[count_ptr - 2].num,
                                          res);
    free(arr_input);
    free(arr_uniq_nums);
    return EXIT_SUCCESS;
}
