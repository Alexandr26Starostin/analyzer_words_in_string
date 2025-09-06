#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <cstdio>
#include <string.h>

#include "list_with_const.h"
#include "strings_and_words.h"

int main ()
{
    error_in_my_program_t status_program = NOT_ERROR;
    char*   str_from_stdin = NULL;

    status_program = read_str_from_stdin (&str_from_stdin);
    if (status_program)
        return status_program;


    //printf ("%s", str_from_stdin);
    
    // char** ptr_words = NULL
    // status_program = read_str_from_stdin (&str_from_stdin);
    // if (status_program)
    //     return status_program;

   // printf ("sizeof ('q') == %ld\n"
            // "sizeof ('д') == %ld\n", 
            // sizeof ('q'), sizeof ('д'));

    // char* ptr_str = str_from_stdin;
    // char symbol = 0;
    // while ((symbol = *ptr_str++) != '\n')
    // {
    //     printf ("sizeof (%c) == %ld\n\n", symbol, sizeof(symbol));
    // }

    word_t* list_words = get_words_from_str (str_from_stdin);
    if (list_words == NULL)
    {
        printf ("Error in %s:%d\n"
                "ptr on list_words == NULL from 'get_words_from_str'\n\n", __FILE__, __LINE__);

        delete_str (str_from_stdin);

        return PTR_LIST_WORDS_NULL;
    }

    print_list_word (list_words);

    delete_list_with_words (list_words);

    //printf ("\n\n%ld\n\n", strlen (str_from_stdin));

    delete_str (str_from_stdin);

    return status_program;
}