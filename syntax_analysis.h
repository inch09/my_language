#ifndef SYNTAX_H
#define SYNTAX_H

#include "defines.h"
#include "lexical_analysis.h"
#include <string.h>

#define GETTYPE get_current_node_type(context)
#define GETOPTYPE get_current_oper_type(context)
#define CUR_FUNC_NAME context->tokens.arr[context->ind_in_arr]->val.func_name
//----------------------------------------------------------
struct arr_tokens_context{
    variable_arr var_arr;
    function_arr func_arr;
    arr_of_tokens tokens;
    int ind_in_arr;
};
//----------------------------------------------------------
node_t* get_general(arr_tokens_context* context);
node_t* get_add(arr_tokens_context* context);
node_t* get_mul(arr_tokens_context* context);
node_t* get_prior(arr_tokens_context* context);
node_t* get_num(arr_tokens_context* context);
node_t* get_var(arr_tokens_context* context);
node_t* get_sqrt(arr_tokens_context* context);

node_t* get_op(arr_tokens_context* context);
node_t* get_if(arr_tokens_context* context);
node_t* get_assign(arr_tokens_context* context);
node_t* get_declaration_var(arr_tokens_context* context);
node_t* get_declaration_func(arr_tokens_context* context);
int get_func_ind(arr_tokens_context* context, const char* func_name);
node_t* get_call(arr_tokens_context* context);
node_t* get_return(arr_tokens_context* context);
node_t* get_while(arr_tokens_context* context);
node_t* get_break(arr_tokens_context* context);
node_t* get_continue(arr_tokens_context* context);
node_t* get_start(arr_tokens_context* context);
node_t* get_end(arr_tokens_context* context);
node_t* get_print(arr_tokens_context* context);
node_t* get_scan(arr_tokens_context* context);
//----------------------------------------------------------
node_t* get_comparison(arr_tokens_context* context);
//----------------------------------------------------------
node_t* syntax_error(const char* err_description);
//----------------------------------------------------------
type_of_node get_current_node_type(arr_tokens_context* context);
type_of_operation get_current_oper_type(arr_tokens_context* context);
// //----------------------------------------------------------

#endif