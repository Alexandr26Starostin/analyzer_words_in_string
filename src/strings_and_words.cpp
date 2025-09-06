#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <iostream>
#include <cstdio>

#include "list_with_const.h"
#include "strings_and_words.h"

static error_in_my_program_t add_word_in_list       (word_t** ptr_word, char* str);
static error_in_my_program_t check_word_in_list     (word_t** ptr_list_words, char* str);
static bool                  compare_words          (char* word_1, char* word_2);
static error_in_my_program_t print_word             (char* str);

//----------------------------------------------------------------------------------------------------

error_in_my_program_t read_str_from_stdin (char** ptr_str)
{
    assert (ptr_str);

    char* str_from_stdin = (char*) calloc (MAX_LEN_STR, sizeof (char));
    if (str_from_stdin == NULL)
    {
        printf ("Error in %s:%d\n"
                "Nor memory for 'str_from_stdin' from 'calloc ()'\n\n", __FILE__, __LINE__);

        return ERROR_IN_CALLOC;
    }

    //wchar_t* save_str = str_from_stdin;
    
    //fread (str_from_stdin, sizeof (wchar_t), MAX_LEN_STR, stdin);

    //wscanf (L"%100l[^\n]", str_from_stdin);

    //wprintf (L"\n\n%ls\n\n", str_from_stdin);

    char* save_str = str_from_stdin; 

    fgets (str_from_stdin, MAX_LEN_STR, stdin);
    if (str_from_stdin == NULL)
    {
        printf ("Error in %s:%d\n"
                "ptr 'str_from_stdin' == NULL from 'fgets ()'\n\n", __FILE__, __LINE__);

        free (save_str);

        return ERROR_IN_FGETS;
    }

    *ptr_str = str_from_stdin;

    return NOT_ERROR;
}

error_in_my_program_t delete_str (void* str)
{
    assert (str);

    free (str);

    return NOT_ERROR;
}

word_t* get_words_from_str (char* str)
{
    assert (str);

    // word_t* list_words = (word_t*) calloc (COUNT_WORD, sizeof (word_t));
    // if (list_words == NULL)
    // {
    //     printf ("Error in %s:%ld\nNot memory for new word in list\n\n", __FILE__, __LINE__);

    //     return NULL;
    // }

    word_t* list_words = NULL;

    //-----------------------------------------------------------------------------------------------

    error_in_my_program_t status_result = NOT_ERROR;

    //printf ("%s", str);

    char symbol_from_str = *str;

    // while (symbol_from_str != '\0')
    // {
    //     symbol_from_str = *(str++);
    //     //printf ("1\n");
    // }

    // return NULL;

    while (symbol_from_str != '\0')
    {
        //printf ("1\n");

        while (symbol_from_str == ' ')
            symbol_from_str = *(++str);

        if (symbol_from_str == '\0' or 
            symbol_from_str == '\n')
            break;
        
        status_result = check_word_in_list (&list_words, str);
        if (status_result) {return NULL;}

        while (symbol_from_str != ' ' and symbol_from_str != '\0')
            symbol_from_str = *(++str);

        //symbol_from_str = *str;
        //symbol_from_str = *(--str);
    }

    //status_result = add_word_in_list (list_words, str);

    return list_words;
}

//---------------------------------------------------------------------------------------------------------

static error_in_my_program_t add_word_in_list (word_t** ptr_ptr_word, char* str)
{
    // if (ptr_word == NULL)
    // {
        word_t* ptr_word = (word_t*) calloc (COUNT_WORD, sizeof (word_t));
        if (ptr_word == NULL)
        {
            printf ("Error in %s:%d\n"
                    "Not memory for new word in list\n\n", __FILE__, __LINE__);

            return NOT_MEMORY_FOR_WORD_IN_LIST;
        }

        ptr_word -> ptr_on_word_in_str     = str;
        ptr_word -> count_this_word_in_str = MIN_COUNT_WORDS;

        *ptr_ptr_word = ptr_word;

        return NOT_ERROR;
   // }

    //else

    // return add_word_in_list (ptr_word -> ptr_on_next_word, str);
}

error_in_my_program_t delete_list_with_words (word_t* list_of_words)
{
    if (list_of_words == NULL)
    {
        return NOT_ERROR;
    }

    delete_list_with_words (list_of_words -> ptr_on_next_word);

    free (list_of_words);

    return NOT_ERROR;
}

static error_in_my_program_t check_word_in_list (word_t** ptr_list_words, char* str)
{
    assert (str);
    assert (ptr_list_words);

    word_t* list_words = *ptr_list_words;

    if (list_words == NULL)
    {
        return add_word_in_list (ptr_list_words, str);
    }

    if (compare_words (list_words -> ptr_on_word_in_str, str))
    {
        (list_words -> count_this_word_in_str)++;

        return NOT_ERROR;
    }

    //else

    return check_word_in_list (&(list_words -> ptr_on_next_word), str);
}

static bool compare_words (char* word_1, char* word_2)     //true  - word_1 == word_2
{                                                          //false - word_1 != word_2
    assert (word_1);
    assert (word_2);

    char symbol_1 = 0;
    char symbol_2 = 0;

    while (symbol_1 != ' '  and symbol_2 != ' '  and
           symbol_1 - symbol_2 == 0)
    {
        symbol_1 = *(word_1++);
        symbol_2 = *(word_2++);
    }

    if (symbol_1 == '\n' or symbol_2 == '\n')
        return true;

    return !(symbol_1 - symbol_2);  
}

error_in_my_program_t print_list_word (word_t* list_words)
{
    assert (list_words);

    printf ("list_of_words:\n");

    printf ("                     word         count_word_in_str    english_letters     russian_letters\n");

    while (list_words)
    {
        print_word (list_words -> ptr_on_word_in_str);
        //printf ("%25s", list_words -> ptr_on_word_in_str);

        printf ("%26ld%19ld%20ld\n", list_words -> count_this_word_in_str, 
                                     list_words -> count_english_letters, 
                                     list_words -> count_english_letters);

        list_words = list_words -> ptr_on_next_word;
    }

    printf ("\n\n");

    return NOT_ERROR;
}

static error_in_my_program_t print_word (char* str)
{
    assert (str);

    char str_for_printf[MAX_LEN_STR_FOR_PRINTF] = {};

    char   symbol = *(str++);
    size_t index  = 0;

    while (symbol != ' ' and symbol != '\0' and symbol != '\n')
    {
        str_for_printf[index++] = symbol;

        symbol = *(str++);
    }

    printf ("%25s", str_for_printf);

    return NOT_ERROR;
}
