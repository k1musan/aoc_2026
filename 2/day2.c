#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    const char * field = "roygbv";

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

    int distance = 0;
    int cur_letter = 1;
    for ( size_t i = 0; i < len; i++ )
    {
        while ( arr[i] != field[cur_letter] )
        {
            distance++;
            cur_letter = (cur_letter + 1) % 6;
        }
        distance++;
        cur_letter = (cur_letter + 1) % 6;
    }

    printf("Distance traveled: %d\n", distance);
    free(arr);
    return EXIT_SUCCESS;
}
