// include/loader.h
#ifndef _LOADER_H_
#define _LOADER_H_

#include <stddef.h>
#include <stdio.h>

#define TRUE 1
#define FALSE 0
#define BUFFER_SIZE 256


// Create structure to store lines of code and how many lines of code there are.
struct basic_code{
    char* lines_of_code;
    size_t amount_of_lines;
    size_t* len_of_line;
    size_t* pos;
};

// loads file into the second argument, the first argument is the file name
// The goal of this function is to load the file into memory
void load_file(char *file_name, struct basic_code *current_code_ptr);

// Frees the basic_code struct
void free_basic_code(struct basic_code *code_to_free);
// basic_code to be freed


// Function loads buffers into allocated space
void load_buffers(size_t len_of_line_buffer[BUFFER_SIZE], size_t pos_buffer[BUFFER_SIZE], struct basic_code* code_to_load, unsigned int load_cycle, unsigned int amount_of_data);
// len_of_line_buffer: buffer for the *len_of_line element in the struct basic_code structure
// pos_buffer: buffer for the *pos element in the struct basic_code structure
// code_to_load: pointing to the structure we'd like to change
// load_cycle: how many buffers have been loaded, calculates where to start this buffer
// amount_of_data: This tells how much data to load. Usually it will be BUFFER_SIZE (256), but at the end it will be the left over lines


#endif
