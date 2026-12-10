#ifndef _LEXER_H_
#define _LEXER_H_
#include <loader.h>

// Declares different token types
typedef enum{
    operator_tkn,
    assign_tkn,
    int_lit_tkn,
    identifier_tkn,
    keyword_tkn,
    unknown_tkn
}token_type;


// defines the tokenized code
struct tokenized_code_line{
    char* _line; // String of the actual line of code
    token_type* _token_list; //Token list for the line of code
};

struct tokenized_code_meta{
    struct tokenized_code_line *tokenized_code;
    size_t amount_of_lines;
};

void tokenize_code(struct tokenized_code_line* tokenized_code, struct basic_code *code_to_tokenize);

void tokenize_line(struct tokenized_code_line *tokenized_code, size_t amount_of_lines);

void return_line(struct basic_code *code_with_lines, size_t line_number, struct tokenized_code_line* tokenized_code_ptr);

void free_tokenized_code(struct tokenized_code_line *tokenized_code, size_t amount_of_lines);

void nullify_tokenized_code(struct tokenized_code_line *tokenized_code, size_t amount_of_lines);

#endif
