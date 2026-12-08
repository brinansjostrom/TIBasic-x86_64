// src/lexer.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lexer.h"
#include "loader.c"



// tokenize_code (function) takes the ptr code_to_tokenize and produces a list of the lines of code
// that are tokenized.
// tokenized_code is a list, each index is a line of code that contains the actual like of code
// and the actual token list for each line of code plus the indexes of the start of the code
void tokenize_code(tokenized_code_line* tokenized_code,struct basic_code *code_to_tokenize){

    // Allocate
    tokenized_code = calloc(code_to_tokenize->amount_of_lines * sizeof(tokenized_code));
    if(tokenized_code == NULL){
        fprintf(stderr, "Memory Allocation Error.\n");
        free_basic_code(code_to_tokenize);
        exit(1);
    }

    for(size_t line_number = 0; line_number < code_to_tokenize->amount_of_lines; line_number++){

        tokenize_line()

    }
    free_basic_code(code_to_tokenize);

    return;
}

void tokenize_line(char *line_of_code, token_type* token_list_ptr){

    return;
}
