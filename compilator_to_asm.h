#ifndef COMPTOASM_H
#define COMPTOASM_H

#include <stdio.h>
#include "defines.h"
// в нашей оперативке процессора переменная лежит под тем же индексом что и в массиве переменных
//--------------------------------------------------
struct compilation_context{
    variable_arr arr_of_var;
    function_arr arr_of_func;
    FILE* asm_file;
    size_t count_of_if;
    size_t count_of_while;
};
//--------------------------------------------------
void from_ast_to_asm(node_t* node, compilation_context* context);
void process_num_node(node_t* node, compilation_context* context);
void process_op_node(node_t* node, compilation_context* context);
void process_var_value_node(node_t* node, compilation_context* context);
//void process_func_node(node_t* node, compilation_context* context);
//--------------------------------------------------
void process_connect_node(node_t* node, compilation_context* context);
void process_assign_node(node_t* node, compilation_context* context);
void process_if_node(node_t* node, compilation_context* context);
//--------------------------------------------------
void process_declaration_node(node_t* node, compilation_context* context);
void process_declaration_var(node_t* node, compilation_context* context);
void process_declaration_func(node_t* node, compilation_context* context);
bool is_func_recursive(node_t* node, compilation_context* context, const char* func_name);
int count_local_vars_of_func(node_t* node, compilation_context* context);

void process_call_node(node_t* node, compilation_context* context);
void process_call_recursive(node_t* node, compilation_context* context);
bool is_ext_call_recursive(node_t* node, compilation_context* context, const char* func_name);
void process_return_recursive_node(node_t* node, compilation_context* context);
void process_return_node(node_t* node, compilation_context* context);
node_t* find_return_function(node_t* node);
int find_func_in_arr_of_func(compilation_context* context, const char* func_name);
//--------------------------------------------------
void process_arithm_op_node(node_t* node, compilation_context* context);
void process_sqrt_op_node(node_t* node, compilation_context* context);
//--------------------------------------------------
void process_while_node(node_t* node, compilation_context* context);
void process_break_node(node_t* node, compilation_context* context);
node_t* find_break_cycle(node_t* node);
void process_continue_node(node_t* node, compilation_context* context);
void process_start_node(node_t* node, compilation_context* context);
void process_end_node(node_t* node, compilation_context* context);
void process_print_node(node_t* node, compilation_context* context);
void process_scan_node(node_t* node, compilation_context* context);
//--------------------------------------------------
type_of_node get_node_type(node_t* node);
type_of_operation get_node_op_type(node_t* node);
//--------------------------------------------------
int find_var_in_arr_of_var(compilation_context* context, const char* var_name);
void assign_value_to_var(node_t* node, compilation_context* context);
//--------------------------------------------------

#endif