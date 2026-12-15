#ifndef LEXIC_H
#define LEXIC_H

#include <stdio.h>
#include "defines.h"
//-----------------------------------------------------------
struct lex_analysis_context{
    const char* str;
    int pos;
    variable_arr var_arr;
    function_arr func_arr;
};
//-----------------------------------------------------
struct arr_of_tokens{
    node_t** arr;
    size_t count_tokens;
};

//-----------------------------------------------------
arr_of_tokens lexical_analyzis(lex_analysis_context* context);
void declare_base_funcs(lex_analysis_context* context);
void declare_one_func(lex_analysis_context* context, const char* base_func_name, int count_param);
//-----------------------------------------------------
bool is_num(lex_analysis_context* context);
node_t* get_number(lex_analysis_context* context);
//-----------------------------------------------------
bool is_func(lex_analysis_context* context);
char* get_func_name(lex_analysis_context* context);
node_t* get_function(lex_analysis_context* context);
node_t* get_decl_func(lex_analysis_context* context);
//-----------------------------------------------------
bool is_oper(lex_analysis_context* context);
node_t* get_oper(lex_analysis_context* context);
//-----------------------------------------------------
bool is_var(lex_analysis_context* context);
char* get_variable_name(lex_analysis_context* context);
node_t* get_variable(lex_analysis_context* context);
node_t* get_decl_var(lex_analysis_context* context);
//-----------------------------------------------------
void skip_non_signif_symb(lex_analysis_context* context);
bool skip_whitespaces_and_newlines(lex_analysis_context* context);
bool skip_comments(lex_analysis_context* context);
//-----------------------------------------------------
void skip_non_signif_symb(lex_analysis_context* context);
bool skip_whitespaces_and_newlines(lex_analysis_context* context);
bool skip_comments(lex_analysis_context* context);
//-----------------------------------------------------
char* create_str_buffer(const char* file_name);
size_t get_file_size(const char* file_name);
//-----------------------------------------------------
bool is_alpha(char c);
bool is_digit(char c);
//-----------------------------------------------------
bool is_next_word_like_this(lex_analysis_context* context, const char* word_of_interest);
int syntax_err(lex_analysis_context* context);
//-----------------------------------------------------
void add_new_var(lex_analysis_context* context, char* var_name);
int add_new_func(lex_analysis_context* context, char* func_name);
//-----------------------------------------------------
bool is_there_var_in_var_arr(lex_analysis_context* context, const char* var_name);
bool is_there_func_in_func_arr(lex_analysis_context* context, const char* func_name);

#endif