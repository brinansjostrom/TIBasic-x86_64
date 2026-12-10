// src/main.c

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <loader.h>
#include <lexer.h>

#define TRUE 1
#define FALSE 0

int main(int argc, char **argv){

    printf("Number of arguments: %d\n", argc);
    for(int num_argument=0; num_argument < argc; num_argument++){
        printf("%s\n", argv[num_argument]);
    }
    if(argv[1] == NULL){
        printf("No argument given.\n");
        exit(1);
    }
    // Initialize and load basic code
    struct basic_code loaded_code;

    // Initialize tokenized code as well
    struct tokenized_code_line *tokenized_code = NULL;

    // Load file into memory
    load_file(argv[1], &loaded_code);

    // Allocate memory for tokenized code
    tokenized_code = calloc(loaded_code.amount_of_lines, sizeof(struct tokenized_code_line));
    if(tokenized_code == NULL){
        fprintf(stderr, "Memory allocation error.\n");
        free_basic_code(&loaded_code);
        exit(1);
    }
    // Set all pointers equal to NULL
    nullify_tokenized_code(tokenized_code, loaded_code.amount_of_lines);

    tokenize_code(tokenized_code, &loaded_code);


    for(int i = 0; i < loaded_code.amount_of_lines; i++){
        printf("%d: %s\n", i+1, tokenized_code[i]._line);
    }

    // FREE THE HEAP
    free_basic_code(&loaded_code);
    free_tokenized_code(tokenized_code, loaded_code.amount_of_lines);

return 0;
}
