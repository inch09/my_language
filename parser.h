#ifndef PARSER_H
#define PARSER_H

#include "defines.h"

//-----------------------------------------------------------
struct str_context{
    const char* str;
    int pos;
};
//-----------------------------------------------------------
node_t* get_G (str_context* context, variable_arr* arr_of_var);
node_t* get_E (str_context* context, variable_arr* arr_of_var);
node_t* get_T (str_context* context, variable_arr* arr_of_var);
node_t* get_P (str_context* context, variable_arr* arr_of_var);
node_t* get_N (str_context* context, variable_arr* arr_of_var);
node_t* get_V (str_context* context, variable_arr* arr_of_var);
node_t* get_F (str_context* context, variable_arr* arr_of_var);
int word_is_func(const char* str);
bool word_is_unary_func(const char* str);
bool word_is_binary_func(const char* str);
node_t* get_UN_F(str_context* context, variable_arr* arr_of_var, type_of_function op_type);
node_t* get_BIN_F(str_context* context, variable_arr* arr_of_var, type_of_function op_type);
node_t* get_ASSIGNMENT(str_context* context, variable_arr* arr_of_var);
node_t* get_IF(str_context* context, variable_arr* arr_of_var);
node_t* get_OP(str_context* context, variable_arr* arr_of_var, type_of_operation* oper);
//-----------------------------------------------------------
bool is_next_word_like_this(str_context* context, const char* word_of_interest);
int syntax_err(str_context* context);
#endif