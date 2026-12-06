// src/loader.c

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "loader.h"


void load_file(char *file_name,
    struct basic_code *current_code_ptr){

    // Initialize the structure that holds the code that we will be compiling
    struct basic_code current_code = {0}; // Holds the code from the file

    // Open file ptr
    FILE* bf_ptr = fopen(file_name, "r"); // Opens and declares bf_ptr as the file ptr
    if(bf_ptr == NULL){
        fprintf(stderr, "\'%s\' cannot be opened.\n", file_name);
        exit(1);
    }


    // Go to end of file
    if(!(fseek(bf_ptr, 0, SEEK_END) == 0)){
        fprintf(stderr, "\'%s\' cannot be loaded.\n", file_name);
        exit(1);
    }



    // Get the position of the end of the file.
    long file_size = ftell(bf_ptr) + 1;
    if (file_size <= 0){
        fprintf(stderr, "\'%s\' cannot be loaded.\n", file_name);
        exit(1);
    }

    if(file_size == 1){
        fprintf(stdout, "\'%s\' is emtpy.\n", file_name);
        free_basic_code(&current_code);
        exit(1);
    }

    // Allocate enough memory to load file into RAM (+1 to account for the offset of starting at 0)
    current_code.lines_of_code = (char*)calloc(file_size, sizeof(char));
    if(current_code.lines_of_code == NULL){
        fprintf(stderr, "Memory allocation error while loading \'%s\'\n", file_name);
        free_basic_code(&current_code);
        exit(1);
    }

    // Go to the beginning of the file
    if(fseek(bf_ptr, 0, SEEK_SET) != 0){
        fprintf(stderr, "\'%s\' cannot be loaded.",file_name);
        free_basic_code(&current_code);
        exit(1);
    }

    // Load file into memory and process increase amount_of_lines
    int current_char = '\0'; // Keeps track of the character that is just read from the file
    int previous_char = '\0'; // Keeps track of the previous character that was read
    size_t file_pos = 0; // Keeps track of file postion
    size_t len_of_line_buffer[BUFFER_SIZE]; // Buffer to keep the length of each line
    size_t pos_buffer[BUFFER_SIZE]; // Buffer to keep the position of each line
    unsigned int buffer_tracker = 0; // tracks where in the buffer the next input will be
    unsigned int cycle_counter = 0; // How many times the buffers have been loaded
    current_code.amount_of_lines = 0;

    // Loads the data from the file into the basic_code structure
    while(TRUE){

        current_char = fgetc(bf_ptr);

        // Checks for end of file
        if(current_char == EOF){

            // Confirming end of file and loads the left over buffer data
            // Adds '\0' to make a complete string
            if(file_pos == file_size - 1){
                printf("\'%s\' loaded.\n", file_name);
                current_code.lines_of_code[file_pos] = '\0';
                load_buffers(len_of_line_buffer, pos_buffer, &current_code, cycle_counter, buffer_tracker);
                break;
            }
            else {
                fprintf(stderr, "Error reading \'%s\'.\n", file_name);
                free_basic_code(&current_code);
                exit(1);
            }
        }

        // Checks if this is the start of a line and loads the file position into pos_buffer
        if((previous_char == '\n' || file_pos == 0) && (current_char != '\n' && current_char != EOF)){ // Checking if the current character is the start of a new line
            pos_buffer[buffer_tracker] = file_pos;
            current_code.amount_of_lines++;
        }

        // Checks if it is the end of a line and loades the length of line into len_of_line_buffer
        if((current_char == '\n' || current_char == EOF) && (previous_char != '\n' && previous_char != EOF) && file_pos != 0){ // Checks if its the end of the lines of code
            len_of_line_buffer[buffer_tracker] = file_pos - pos_buffer[buffer_tracker];
            buffer_tracker++;

            // Checks if the buffer is ready to be loaded
            if(buffer_tracker == BUFFER_SIZE){
                buffer_tracker = 0;
                load_buffers(len_of_line_buffer,
                    pos_buffer,
                    &current_code,
                    cycle_counter,
                    BUFFER_SIZE);
                cycle_counter++;
            }
        }
        current_code.lines_of_code[file_pos] = current_char;
        file_pos++;
        previous_char = current_char;
    }



    // Close file ptr
    if(fclose(bf_ptr) == EOF){
       fprintf(stderr, "File cannot be closed: %s\n", file_name);
       free_basic_code(&current_code);
       exit(1);
    }

    *current_code_ptr = current_code;
    return;
}


void load_buffers(size_t len_of_line_buffer[BUFFER_SIZE],
    size_t pos_buffer[BUFFER_SIZE],
    struct basic_code* code_to_load,
    unsigned int load_cycle,
    unsigned int amount_of_data){

    unsigned int starting_index = load_cycle * BUFFER_SIZE; // This tells the function where to start loading the buffer.

    // Decides how much to allocate or reallocate
    if(load_cycle == 0){ // Allocate the correct amount

        code_to_load->len_of_line = calloc(amount_of_data, sizeof(size_t));
        if(code_to_load->len_of_line == NULL){
            fprintf(stderr, "Memory allocation error.\n");
            free_basic_code(code_to_load);
            exit(1);
        }

        code_to_load->pos = calloc(amount_of_data, sizeof(size_t));
        if(code_to_load->pos == NULL){
            fprintf(stderr, "Memory allocation error.\n");
            free_basic_code(code_to_load);
            exit(1);
        }
    }
    else if (load_cycle>=1){ // reallocate for the next buffer
        code_to_load->len_of_line = realloc(code_to_load->len_of_line,(starting_index+amount_of_data) * sizeof(size_t));
        if(code_to_load->len_of_line == NULL){
            fprintf(stderr, "Memory allocation error.\n");
            free_basic_code(code_to_load);
            exit(1);
        }
        code_to_load->pos = realloc(code_to_load->pos,(starting_index+amount_of_data) * sizeof(size_t));
        if(code_to_load->pos == NULL){
            fprintf(stderr, "Memory allocation error.\n");
            free_basic_code(code_to_load);
            exit(1);
        }
    }
    else{
        fprintf(stderr, "Invalid load cycle count\n");
        free_basic_code(code_to_load);
        exit(1);
    }

    // Load buffer data to the structure
    for(unsigned int buffer_index = 0; buffer_index < amount_of_data; buffer_index++){

        code_to_load->len_of_line[starting_index + buffer_index] = len_of_line_buffer[buffer_index];
        code_to_load->pos[starting_index + buffer_index] = pos_buffer[buffer_index];
    }

    return;
}


void free_basic_code(struct basic_code *code_to_free){
    free(code_to_free->lines_of_code);
    free(code_to_free->len_of_line);
    free(code_to_free->pos);
    return;
}
