// src/lexer.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lexer.h"

typedef enum{
    operator,
    assign,
    integer_literal,
    identifier,
    keyword
}token_type;
