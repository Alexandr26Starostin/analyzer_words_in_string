#ifndef STRINGS_AND_WORDS_H_
#define STRINGS_H_

#include "list_with_const.h"

error_in_my_program_t read_str_from_stdin    (char** ptr_str);
error_in_my_program_t delete_str             (void*     str);
word_t*               get_words_from_str     (char* str);
error_in_my_program_t delete_list_with_words (word_t* list_of_words);
error_in_my_program_t print_list_word        (word_t* list_words);

#endif