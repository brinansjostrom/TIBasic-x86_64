#ifndef _LEXER_H_
#define _LEXER_H_
#include <loader.h>

// Declares different token types
typedef enum{
    operator_tkn,
    assign_tkn,
    integer_literal_tkn,
    identifier_tkn,
    keyword_tkn,
    unknown_tkn
}token_type;


// defines the tokenized code
struct tokenized_code_line{
    char* line; // String of the actual line of code
    token_type* token_list; //Token list for the line of code
};

void tokenize_code(struct tokenized_code_line* tokenized_code, struct basic_code *code_to_tokenize);

void tokenize_line(char *line_of_code, token_type* token_list_ptr);

void return_line(struct basic_code *code_with_lines, size_t line_number, char *actual_line);

#endif
