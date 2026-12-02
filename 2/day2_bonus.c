#include <stdio.h>
#include <stdlib.h>
#include <string.h>

constexpr int COLORS = 6;

int main()
{
    printf("Enter the robot's program:\n");
    
    char* arr = (char*)malloc(sizeof(char));
    size_t len = 0;
    size_t size = 1;

    char input;
    while ( scanf(" %c", &input) == 1 )
    {
        if ( len == size )
        {
            size *= 2;
            arr = (char*)realloc(arr, size * sizeof(char));
        }
        arr[len] = input;
        len++;
    }


    int arr_count[COLORS];
    for ( size_t i = 0; i < COLORS; i++ )
    {
        arr_count[i] = 0;
    }

    for ( size_t i = 0; i < len; i++ )
    {
        switch (arr[i])
        {
            case 'r':
                arr_count[0] += 1;
                break;
            case 'o':
                arr_count[1] += 1;
                break;
            case 'y':
                arr_count[2] += 1;
                break;
            case 'g':
                arr_count[3] += 1;
                break;
            case 'b':
                arr_count[4] += 1;
                break;
            case 'v':
                arr_count[5] += 1;
                break;
        }
    }

    int distance;
    int let_dist = COLORS;
    
    distance = let_dist * arr_count[0];

    for ( size_t i = COLORS - 1; i > 0; i-- )
    {
        if ( arr_count[i] == 0 )
        {
            let_dist--;
            continue;
        }
        let_dist--;
        distance += let_dist;
        distance += (arr_count[i] - 1) * 6;
        let_dist = COLORS;
    }

    printf("Distance traveled: %d\n", distance);
    free(arr);
    return EXIT_SUCCESS;
}
