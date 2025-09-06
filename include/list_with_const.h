#ifndef LIST_WITH_CONSTS_H_
#define LIST_WITH_CONSTS_H_

const size_t MAX_LEN_STR            = 100;
const size_t COUNT_WORD             = 1;
const size_t MAX_LEN_WORD           = 100;
const size_t MIN_COUNT_WORDS        = 1;
const size_t MAX_LEN_STR_FOR_PRINTF = 25;

enum error_in_my_program_t
{
    NOT_ERROR                   = 0,
    ERROR_IN_FGETS              = 1,
    ERROR_IN_CALLOC             = 2,
    NOT_MEMORY_FOR_WORD_IN_LIST = 3,
    PTR_LIST_WORDS_NULL         = 4
};

struct word_t
{
    char*   ptr_on_word_in_str;
    size_t  count_this_word_in_str;
    size_t  count_english_letters;
    size_t  count_russian_letters;
    word_t* ptr_on_next_word;
};

#endif