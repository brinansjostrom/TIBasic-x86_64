// src/lexer.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <lexer.h>
#include <loader.h>
#include <regex.h>



// tokenize_code (function) takes the ptr code_to_tokenize and produces a list of the lines of code
// that are tokenized.
// tokenized_code is a list, each index is a line of code that contains the actual like of code
// and the actual token list for each line of code plus the indexes of the start of the code
void tokenize_code(struct tokenized_code_line* tokenized_code,struct basic_code *code_to_tokenize){

    // Go through each line and tokenize it
    for(size_t line_number = 0; line_number < code_to_tokenize->amount_of_lines; line_number++){
        return_line(code_to_tokenize, line_number, tokenized_code);
        //tokenize_line(tokenized_code, code_to_tokenize->amount_of_lines);
    }
    //free_basic_code(code_to_tokenize);

    return;
}
/*Regex queries
 * operator_tkn: (\+)|(-(?!>))|(\*)|\/
 * assign_tkn: /->/gm
 * int_lit_tkn: /(?<![A-Z0-9])\d+/gm
 * identifier_tkn: /[A-Z]+[0-9]+/gm
 * keyword_tkn:
 * unknown_tkn:
 */


void tokenize_line(struct tokenized_code_line *tokenized_code, size_t amount_of_lines){


    // Compile regular expressions
    regex_t re_operator_tkn;
    if(regcomp(&re_operator_tkn, "(\\+)|(-(?!>))|(\\*)|\\/", ) != 0){
        fprintf(stderr, "Regex error.\n");
        exit(1);
    }
    regex_t re_assign_tkn;
    regex_t re_int_lit_tkn;
    regex_t re_identifier_tkn;




    return;
}


// Takes a line and inserts it into the actual_line char*
void return_line(struct basic_code *code_with_lines, size_t line_number, struct tokenized_code_line* tokenized_code_ptr){

    size_t file_pos = code_with_lines->pos[line_number];
    size_t len_of_line = code_with_lines->len_of_line[line_number];
    tokenized_code_ptr[line_number]._line = calloc((len_of_line + 1), sizeof(char));
    if(tokenized_code_ptr[line_number]._line == NULL){
        fprintf(stderr, "Memory allocation error.\n");
        free_basic_code(code_with_lines);
        exit(1);
    }

    // Loop runs through the specific line and insterts into the actual_line variable
    for(int i = file_pos; i < (file_pos + len_of_line+1); i++){
        if(i==(file_pos + len_of_line)){
            tokenized_code_ptr[line_number]._line[i-file_pos] = '\0';
        }
        else{
            tokenized_code_ptr[line_number]._line[i-file_pos] = code_with_lines->lines_of_code[i];
        }

    }
    return;
}


// Frees pointers and the main pointer, WILL NEED TO SET TO NULL OUTSIDE THIS FUNCTION
void free_tokenized_code(struct tokenized_code_line *tokenized_code, size_t amount_of_lines){

    // Go through each line, free and nullify
    for(int line_number = 0; line_number < amount_of_lines; line_number++){
        free(tokenized_code[line_number]._line);
        tokenized_code[line_number]._line = NULL;
        free(tokenized_code[line_number]._token_list);
        tokenized_code[line_number]._token_list = NULL;
    }
    free(tokenized_code);
    return;
}


void nullify_tokenized_code(struct tokenized_code_line *tokenized_code, size_t amount_of_lines){

    // GO through each line and nullify.
    for(int line_number = 0; line_number < amount_of_lines; line_number++){
        tokenized_code[line_number]._line = NULL;
        tokenized_code[line_number]._token_list = NULL;
    }
    return;
}
