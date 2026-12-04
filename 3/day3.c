#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char* line = NULL;
    size_t cap = 0;
    ssize_t len_line;

    char** lines = (char**)malloc(sizeof(char*));
    size_t size = 1;
    size_t len_lines = 0;

    int cols, rows;
    int trees = 0;

    printf("Enter a line:\n");
    while ( (len_line = getline(&line, &cap, stdin)) != EOF )
    {       
        if ( len_line - 1 != 0 )
        {
            cols = (int)len_line - 1;
        }
        if ( len_line > 0 && line[len_line - 1] == '\n' )
            line[len_line - 1] = '\0';

        if ( len_lines == size )
        {
            size *= 2;
            lines = (char**)realloc(lines, size * sizeof(char*));
        }
        lines[len_lines] = strdup(line);
        len_lines++;
    }

    if ( len_lines == 0 )
    {
        printf("No input!\n");
        free(line);
        for ( size_t i = 0; i < len_lines; i++ )
        {
            free(lines[i]);
        }
        free(lines);
        return EXIT_SUCCESS;
    }

    rows = (int)len_lines;

    // printf("%d %d\n", rows, cols);
    
    for ( int i = 0; i < rows - 1; i++ )
    {
        for ( int j = 0; j < cols - 1; j++ )
        {
            if ( lines[i][j] == '#' )
            {
                int a = i + 1;
                int b = j + 1;

                // printf("Hit 1!\ni=%d j=%d\n", i, j);
                // printf("Hit! (at %d %d)\n", i, j);
                while ( a < rows && b < cols )
                {
                    // printf("a=%d b=%d\n", a, b);
                    if ( lines[i][b] == '#' && 
                         lines[a][j] == '#' &&
                         lines[a][b] == '#' )
                    {
                        // printf("Hit2!\n");
                        trees++;
                    }
                    a++;
                    b++;
                }
            }
        }
    }

    printf("Tress: %d\n", trees);

    free(line);
    for ( size_t i = 0; i < len_lines; i++ )
    {
        free(lines[i]);
    }
    free(lines);
    return EXIT_SUCCESS;
}

