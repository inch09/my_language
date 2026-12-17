#include "syntax_analysis.h"
#include "lexical_analysis.h"
#include "tree_base_func.h"
#include "dsl.h"
#include <assert.h>
// //----------------------------------------------------------
//-----------------------------------------------------------
node_t* get_general(arr_tokens_context* context){
    assert(context);
    context->ind_in_arr = 0;
    if(context->tokens.count_tokens <= 0) return syntax_error("zero tokens");
    if(GETTYPE(context) != OP && GETTYPE(context) != FUNC) return syntax_error("first token is not op or func");

    node_t* global_connect_node = _OP(CONNECT_NODE);
    node_t* current_connect_node = global_connect_node;

    node_t* first_op_node = get_op(context);

    set_node_left(global_connect_node, first_op_node);
    set_node_parent(first_op_node, global_connect_node);

    while((size_t) context->ind_in_arr < context->tokens.count_tokens){
        node_t* new_connect_node = _OP(CONNECT_NODE);
        set_node_right(current_connect_node, new_connect_node);
        set_node_parent(new_connect_node, current_connect_node);

        node_t* new_op_node = get_op(context);
        set_node_left(new_connect_node, new_op_node);
        set_node_parent(new_op_node, current_connect_node);

        current_connect_node = new_connect_node;
    }
    return global_connect_node; 
}

//-----------------------------------------------------------
node_t* get_add(arr_tokens_context* context){
    assert(context);
    //if(GETTYPE(context) != OP) return syntax_error("error call get_add()");

    node_t* general_add_node = get_mul(context);
    while(GETOPTYPE(context) == ADD ||
          GETOPTYPE(context) == SUB){

        node_t* op_node = NULL;
        if(GETOPTYPE(context) == ADD) op_node = _OP(ADD);
        else op_node = _OP(SUB);
        context->ind_in_arr++;

        node_t* second_addend = get_mul(context);
        link_nodes(op_node, general_add_node, second_addend);
        general_add_node = op_node;
    }

    return general_add_node;
}
//-----------------------------------------------------------
node_t* get_mul(arr_tokens_context* context){
    assert(context);
    //if(GETTYPE(context) != OP) return syntax_error("error call get_mul()");

    node_t* general_mul_node = get_prior(context);
    while(GETOPTYPE(context) == MUL ||
          GETOPTYPE(context) == DIV){

        node_t* op_node = NULL;
        if(GETOPTYPE(context) == MUL) op_node = _OP(MUL);
        else op_node = _OP(DIV);
        context->ind_in_arr++;

        node_t* second_factor = get_mul(context);
        link_nodes(op_node, general_mul_node, second_factor);
        general_mul_node = op_node;
    }

    return general_mul_node;
}
//-----------------------------------------------------------
node_t* get_prior(arr_tokens_context* context){
    assert(context);

    if(GETOPTYPE(context) == OPBRACKET){
        context->ind_in_arr++;
        node_t* add_node = get_add(context);
        if(GETOPTYPE(context) != CLBRACKET) return syntax_error("forget close bracket in prior add_node");
        context->ind_in_arr++;
        return add_node;
    }
    if(GETTYPE(context) == NUM) return get_num(context);
    if(GETTYPE(context) == VAR) return get_var(context);
    if(GETTYPE(context) == OP && GETOPTYPE(context) == SQRT) return get_sqrt(context);

    return syntax_error("unknown type of prior");
}
//-----------------------------------------------------------
node_t* get_num(arr_tokens_context* context){
    assert(context);

    if(GETTYPE(context) != NUM) return syntax_error("error call get_num()");

    node_t* num_node = _NUM(context->tokens.arr[context->ind_in_arr]->val.num);
    context->ind_in_arr++;

    return num_node;
}
//-----------------------------------------------------------
node_t* get_var(arr_tokens_context* context){
    assert(context);

    if(GETTYPE(context) != VAR) return syntax_error("error call get_var()");

    node_t* var_node = _VAR(context->tokens.arr[context->ind_in_arr]->val.var_name);
    context->ind_in_arr++;

    return var_node;
}
//-----------------------------------------------------------
node_t* get_sqrt(arr_tokens_context* context){
    assert(context);
    if(GETTYPE(context) != OP || GETOPTYPE(context) != SQRT) return syntax_error("error call get_sqrt()");
    node_t* sqrt_node =  _OP(SQRT);
    context->ind_in_arr++;

    if(GETTYPE(context) != OP || GETOPTYPE(context) != OPBRACKET) return syntax_error("forget open bracket after sqrt");
    context->ind_in_arr++;

    node_t* add_node = get_add(context);
    link_nodes(sqrt_node, add_node, NULL);

    if(GETTYPE(context) != OP || GETOPTYPE(context) != CLBRACKET) return syntax_error("forget close bracket after sqrt");
    context->ind_in_arr++;


    return sqrt_node;
}
//-----------------------------------------------------------
node_t* get_op(arr_tokens_context* context){
    assert(context);

    if(GETTYPE(context) == VAR) return get_assign(context);

    if(GETTYPE(context) != OP) return syntax_error("it is no operation");
    if(GETOPTYPE(context) == IF) return get_if(context);
    if(GETOPTYPE(context) == DECLARATION){
        context->ind_in_arr++;
        if(GETTYPE(context) == VAR){
            context->ind_in_arr--;
            return get_declaration_var(context);
        }
        else if(GETTYPE(context) == FUNC){
            context->ind_in_arr--;
            return get_declaration_func(context);
        }
        else return syntax_error("unknown type_of_declaration");
    }
    if(GETOPTYPE(context) == CALL) return get_call(context);
    if(GETOPTYPE(context) == RETURN) return get_return(context);
    if(GETOPTYPE(context) == WHILE) return get_while(context);
    if(GETOPTYPE(context) == BREAK) return get_break(context);
    if(GETOPTYPE(context) == CONTINUE) return get_continue(context);
    if(GETOPTYPE(context) == START) return get_start(context);
    if(GETOPTYPE(context) == END) return get_end(context);
    if(GETOPTYPE(context) == PRINT) return get_print(context);



    if(GETOPTYPE(context) == CLBRACE) printf("<%d>\n", context->ind_in_arr);
    syntax_error("unknown type of oper");
    return NULL;
}
//-----------------------------------------------------------
node_t* get_if(arr_tokens_context* context){
    assert(context);

    if(GETOPTYPE(context) != IF) return syntax_error("error call get_if()");
    printf("<%d, %zu>\n", context->ind_in_arr, context->tokens.count_tokens);


    node_t* if_node = _OP(IF);
    context->ind_in_arr++;
    
    if(GETTYPE(context) != OP || GETOPTYPE(context) != OPBRACKET) return syntax_error("forget open bracket in condition if");
    context->ind_in_arr++;

    node_t* condition_node = get_comparison(context);
    
    if(GETTYPE(context) != OP || GETOPTYPE(context) != CLBRACKET) return syntax_error("forget close bracket in condition if");
    context->ind_in_arr++;

    if(GETTYPE(context) != OP || GETOPTYPE(context) != OPBRACE) return syntax_error("forget open brace in argument if");
    context->ind_in_arr++;

    node_t* arg_if = get_op(context);

    node_t* general_connect_node = _OP(CONNECT_NODE);
    node_t* current_connect_node = general_connect_node;
    link_nodes(if_node, condition_node, general_connect_node);
    set_node_left(general_connect_node, arg_if);
    set_node_parent(arg_if, general_connect_node);


    while(GETTYPE(context) != OP || GETOPTYPE(context) != CLBRACE){
        node_t* new_connect_node = _OP(CONNECT_NODE);
        set_node_right(current_connect_node, new_connect_node);
        set_node_parent(new_connect_node, current_connect_node);

        node_t* new_node = get_op(context);

        set_node_left(new_connect_node, new_node);
        set_node_parent(new_node, new_connect_node);

        current_connect_node = new_connect_node;   
    }

    printf("<%d, %zu>\n", context->ind_in_arr, context->tokens.count_tokens);
    if(GETTYPE(context) != OP || GETOPTYPE(context) != CLBRACE) return syntax_error("forget close brace in argument if");
    context->ind_in_arr++;


    return if_node;
}
//-----------------------------------------------------------
node_t* get_assign(arr_tokens_context* context){
    assert(context);

    //TODO getValue()
    if(GETTYPE(context) != VAR) return syntax_error("error call get_assign()");
    node_t* var_node = get_var(context);
    
    if(GETOPTYPE(context) != ASSIGN) return syntax_error("forget symb of assignment");
    node_t* assign_node = _OP(ASSIGN);
    context->ind_in_arr++;
    printf("<%s>, <%d>\n", var_node->val.var_name, assign_node->val.oper_type);

    node_t* arg_of_assign = NULL;
    if(GETTYPE(context) == OP && GETOPTYPE(context) == CALL) arg_of_assign = get_call(context);
    else if(GETTYPE(context) == OP && GETOPTYPE(context) == SCAN) arg_of_assign = get_scan(context);
    else arg_of_assign = get_add(context);
    //printf("arg = %d\n", arg_of_assign->val.num);    
    link_nodes(assign_node, var_node, arg_of_assign);

    if(GETTYPE(context) != OP || GETOPTYPE(context) != SEPAR) return syntax_error("forget separation symbol in assignment");
    context->ind_in_arr++;
    return assign_node;
}
//-----------------------------------------------------------
node_t* get_declaration_var(arr_tokens_context* context){
    assert(context);

    if(GETOPTYPE(context) != DECLARATION) return syntax_error("error call get_declaration_var()");
    node_t* declaration_node = _OP(DECLARATION);
    context->ind_in_arr++;

    if(GETTYPE(context) != VAR) return syntax_error("declaration without var");
    node_t* var_node =  get_var(context);

    if(GETTYPE(context) != OP || GETOPTYPE(context) != ASSIGN) return syntax_error("declaration without initialization is prohibited");
    node_t* assign_node = _OP(ASSIGN);
    context->ind_in_arr++;

    node_t* value_of_declaration = NULL;
    if(GETTYPE(context) == OP && GETOPTYPE(context) == CALL) value_of_declaration = get_call(context);
    else if(GETTYPE(context) == OP && GETOPTYPE(context) == SCAN) value_of_declaration = get_scan(context);
    else value_of_declaration = get_add(context);

    link_nodes(assign_node, var_node, value_of_declaration);

    set_node_left(declaration_node, assign_node);
    set_node_parent(assign_node, declaration_node);



    if(GETTYPE(context) != OP || GETOPTYPE(context) != SEPAR) return syntax_error("forget separation symbol in declaration");
    context->ind_in_arr++;
    
    return declaration_node;
}
//-----------------------------------------------------------
node_t* get_declaration_func(arr_tokens_context* context){
    assert(context);

    if(GETOPTYPE(context) != DECLARATION) return syntax_error("error call get_declaration_func()");
    node_t* declaration_node = _OP(DECLARATION);
    context->ind_in_arr++;

    if(GETTYPE(context) != FUNC) return syntax_error("declaration func without name");

    char* func_name = context->tokens.arr[context->ind_in_arr]->val.func_name;//current_name or current_token
    node_t* func_node =  _FUNC(func_name);
    context->ind_in_arr++;
    link_nodes(declaration_node, func_node, NULL);

    if(GETTYPE(context) != OP || GETOPTYPE(context) != OPBRACKET) return syntax_error("declaration func without open bracket");
    context->ind_in_arr++;

    //пока один параметр

    int ind_of_func = get_func_ind(context, func_name);
    if(GETTYPE(context) == OP && GETOPTYPE(context) == DECLARATION){
        node_t* declaration_node = _OP(DECLARATION);
        context->ind_in_arr++;
        link_nodes(func_node, NULL, declaration_node);

        node_t* var_node = get_var(context);
        context->func_arr.arr[ind_of_func].param_name = var_node->val.var_name;
        link_nodes(declaration_node, var_node, NULL);

        if(ind_of_func < 0) return syntax_error("At the tokenization stage, the function was not added to the array");
        context->func_arr.arr[ind_of_func].count_parameters = 1;
    }
    else{
        context->func_arr.arr[ind_of_func].count_parameters = 0;
    }

    if(GETTYPE(context) != OP || GETOPTYPE(context) != CLBRACKET) return syntax_error("declaration func without close bracket");
    context->ind_in_arr++;
    if(GETTYPE(context) != OP || GETOPTYPE(context) != OPBRACE) return syntax_error("declaration func without open brace");
    context->ind_in_arr++;

    node_t* global_connect_node = _OP(CONNECT_NODE);
    //тут будет правая лмнковка с аргументами
    link_nodes(func_node, global_connect_node, NULL);
    node_t* current_connect_node = global_connect_node;

    //without param dsl
    while((GETTYPE(context) != OP || GETOPTYPE(context) != CLBRACE)){
        node_t* node = NULL;
        node_t* new_connect_node = _OP(CONNECT_NODE);
        if(GETTYPE(context) == OP && GETOPTYPE(context) == DECLARATION){
            context->ind_in_arr++;
            if(GETTYPE(context) == FUNC) return syntax_error("You cannot declare a function within the body of another function");
            else context->ind_in_arr--;
        }
        node = get_op(context);
        link_nodes(current_connect_node, node, new_connect_node);
        current_connect_node = new_connect_node;
    }

    if(GETTYPE(context) != OP || GETOPTYPE(context) != CLBRACE) return syntax_error("forget close brace in func declaration");
    context->ind_in_arr++;
    
    return declaration_node;
}
//-----------------------------------------------------------
int get_func_ind(arr_tokens_context* context, const char* func_name){
    assert(context);
    assert(func_name);
    
    for(size_t i = 0; i < context->func_arr.num_of_functions; i++){
        if(strcmp(func_name, context->func_arr.arr[i].name) == 0){
            return i;
        }
    }
    
    return -1;
}
//-----------------------------------------------------------
node_t* get_call(arr_tokens_context* context){
    assert(context);
    if(GETTYPE(context) != OP || GETOPTYPE(context) != CALL) return syntax_error("error call get_call()");
    node_t* call_node =  _OP(CALL);
    context->ind_in_arr++;

    char* func_name = context->tokens.arr[context->ind_in_arr]->val.func_name;
    node_t* func_node =  _FUNC(func_name);
    context->ind_in_arr++;
    link_nodes(call_node, func_node, NULL);

    if(GETTYPE(context) != OP || GETOPTYPE(context) != OPBRACKET) return syntax_error("forget open bracket in function call");
    context->ind_in_arr++;

    int ind_of_func = get_func_ind(context, func_name);
    if(ind_of_func < 0) return syntax_error("_At the tokenization stage, the function was not added to the array");
    if(context->func_arr.arr[ind_of_func].count_parameters == 1){
        node_t* func_param = get_add(context);
        link_nodes(call_node, NULL, func_param);
    }

    if(GETTYPE(context) != OP || GETOPTYPE(context) != CLBRACKET) return syntax_error("forget close bracket in function call");
    context->ind_in_arr++;

    //здесь будет линковка с параметрами
    return call_node;
}
//-----------------------------------------------------------
node_t* get_return(arr_tokens_context* context){
    assert(context);
    if(GETTYPE(context) != OP || GETOPTYPE(context) != RETURN) return syntax_error("error call get_return()");
    node_t* return_node =  _OP(RETURN);
    context->ind_in_arr++;

    node_t* arg_of_return =  get_add(context);
    
    if(GETTYPE(context) != OP || GETOPTYPE(context) != SEPAR) return syntax_error("forget separation symbol after return");
    context->ind_in_arr++;

    link_nodes(return_node, arg_of_return, NULL);
    //здесь будет линковка с параметрами
    return return_node;
}
//-----------------------------------------------------------
node_t* get_while(arr_tokens_context* context){
    assert(context);

    if(GETOPTYPE(context) != WHILE) return syntax_error("error call get_while()");

    node_t* while_node = _OP(WHILE);
    context->ind_in_arr++;
    
    if(GETTYPE(context) != OP || GETOPTYPE(context) != OPBRACKET) return syntax_error("forget open bracket in condition while");
    context->ind_in_arr++;

    node_t* condition_node = get_comparison(context);

    if(GETTYPE(context) != OP || GETOPTYPE(context) != CLBRACKET) return syntax_error("forget close bracket in condition while");
    context->ind_in_arr++;

    if(GETTYPE(context) != OP || GETOPTYPE(context) != OPBRACE) return syntax_error("forget open brace in argument while");
    context->ind_in_arr++;

    node_t* arg_while = get_op(context);

    node_t* general_connect_node = _OP(CONNECT_NODE);
    node_t* current_connect_node = general_connect_node;
    link_nodes(while_node, condition_node, general_connect_node);
    set_node_left(general_connect_node, arg_while);
    set_node_parent(arg_while, general_connect_node);


    while(GETTYPE(context) != OP || GETOPTYPE(context) != CLBRACE){
        node_t* new_connect_node = _OP(CONNECT_NODE);
        set_node_right(current_connect_node, new_connect_node);
        set_node_parent(new_connect_node, current_connect_node);

        node_t* new_node = get_op(context);

        set_node_left(new_connect_node, new_node);
        set_node_parent(new_node, new_connect_node);

        current_connect_node = new_connect_node;   
    }

    if(GETTYPE(context) != OP || GETOPTYPE(context) != CLBRACE) return syntax_error("forget close brace in argument while");
    context->ind_in_arr++;


    return while_node;
}
//-----------------------------------------------------------
node_t* get_break(arr_tokens_context* context){
    assert(context);
    if(GETTYPE(context) != OP || GETOPTYPE(context) != BREAK) return syntax_error("error call get_break()");
    node_t* break_node =  _OP(BREAK);
    context->ind_in_arr++;
    if(GETTYPE(context) != OP || GETOPTYPE(context) != SEPAR) return syntax_error("forget separation symbol after break");
    context->ind_in_arr++;

    return break_node;
}
//-----------------------------------------------------------
node_t* get_continue(arr_tokens_context* context){
    assert(context);
    if(GETTYPE(context) != OP || GETOPTYPE(context) != CONTINUE) return syntax_error("error call get_continue()");
    node_t* continue_node =  _OP(CONTINUE);
    context->ind_in_arr++;
    if(GETTYPE(context) != OP || GETOPTYPE(context) != SEPAR) return syntax_error("forget separation symbol after continue");
    context->ind_in_arr++;

    return continue_node;
}
//-----------------------------------------------------------
node_t* get_start(arr_tokens_context* context){
    assert(context);
    if(GETTYPE(context) != OP || GETOPTYPE(context) != START) return syntax_error("error call get_start()");
    node_t* start_node =  _OP(START);
    context->ind_in_arr++;

    return start_node;
}
//-----------------------------------------------------------
node_t* get_end(arr_tokens_context* context){
    assert(context);
    if(GETTYPE(context) != OP || GETOPTYPE(context) != END) return syntax_error("error call get_end()");
    node_t* end_node =  _OP(END);
    context->ind_in_arr++;

    return end_node;
}
//-----------------------------------------------------------
node_t* get_print(arr_tokens_context* context){
    assert(context);
    if(GETTYPE(context) != OP || GETOPTYPE(context) != PRINT) return syntax_error("error call get_print()");
    node_t* print_node =  _OP(PRINT);
    context->ind_in_arr++;

    if(GETTYPE(context) != OP || GETOPTYPE(context) != OPBRACKET) return syntax_error("forget open bracket after print");
    context->ind_in_arr++;

    node_t* add_node = get_add(context);
    link_nodes(print_node, add_node, NULL);

    if(GETTYPE(context) != OP || GETOPTYPE(context) != CLBRACKET) return syntax_error("forget close bracket after print");
    context->ind_in_arr++;

    if(GETTYPE(context) != OP || GETOPTYPE(context) != SEPAR) return syntax_error("forget separation symbol after print");
    context->ind_in_arr++;

    return print_node;
}
//-----------------------------------------------------------
node_t* get_scan(arr_tokens_context* context){
    assert(context);
    if(GETTYPE(context) != OP || GETOPTYPE(context) != SCAN) return syntax_error("error call get_end()");
    node_t* scan_node =  _OP(SCAN);
    context->ind_in_arr++;

    return scan_node;
}
//-----------------------------------------------------------
node_t* get_comparison(arr_tokens_context* context){
    assert(context);

    node_t* add1_node =  get_add(context);

    node_t* compare_node = NULL;
    if(GETTYPE(context) == OP && GETOPTYPE(context) == GREATER){
        compare_node = _OP(GREATER);
    }
    else if(GETTYPE(context) == OP && GETOPTYPE(context) == LESS){
        compare_node = _OP(LESS);
    }
    else if(GETTYPE(context) == OP && GETOPTYPE(context) == EQUAL){
        compare_node = _OP(EQUAL);
    }
    else return syntax_error("unknown type of comparison");
    context->ind_in_arr++;

    node_t* add2_node = get_add(context);

    link_nodes(compare_node, add1_node, add2_node);
    return compare_node;
}
//-----------------------------------------------------------
type_of_node get_current_node_type(arr_tokens_context* context){
    assert(context);
    return context->tokens.arr[context->ind_in_arr]->type;
}
//-----------------------------------------------------------
type_of_operation get_current_oper_type(arr_tokens_context* context){
    assert(context);
    return context->tokens.arr[context->ind_in_arr]->val.oper_type;
}
//-----------------------------------------------------------
node_t* syntax_error(const char* err_description){
    assert(err_description);
    printf("%s\n", err_description);
    assert(0);
    return NULL;
}