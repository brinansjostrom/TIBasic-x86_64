#ifndef _LOADER_H_
#define _LOADER_H_
#include "loader.h"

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
typedef struct{
    char* line; // String of the actual line of code
    token_type* token_list; //Token list for the line of code
}tokenized_code_line;

void tokenize_code(struct basic_code code_to_tokenize);

void tokenize_line(char *line_of_code, token_type* token_list_ptr);



#endif
