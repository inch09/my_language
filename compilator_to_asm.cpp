#include "lexical_analysis.cpp"
#include "syntax_analysis.cpp"
// в нашей оперативке процессора переменная лежит под тем же индексом что и в массиве переменных
//--------------------------------------------------
struct compilation_context{
    variable_arr arr_of_var;
    function_arr arr_of_func;
    FILE* asm_file;
};
//--------------------------------------------------
void from_ast_to_asm(node_t* node, compilation_context* context);
void process_num_node(node_t* node, compilation_context* context);
void process_var_node(node_t* node, compilation_context* context);
void process_var_node(node_t* node, compilation_context* context);
void process_var_node(node_t* node, compilation_context* context);
type_of_node get_node_type(node_t* node);
type_of_operation get_node_op_type(node_t* node);
//--------------------------------------------------
void from_ast_to_asm(node_t* node, compilation_context* context){
    assert(node);
    assert(context);
    
    type_of_node type = get_node_type(node);
    if(type == NUM) process_num_node(node, context);  
    if(type == VAR) process_var_value_node(node, context);
    if(type == FUNC) process_func_node(node, context);
    if(type == OP) process_op_node(node, context);
}
//--------------------------------------------------
void process_num_node(node_t* node, compilation_context* context){
    assert(node);
    assert(context);
    if(get_node_type(node) != NUM){
        printf("error call process_num_node");
        return;
    }

    fprintf(context->asm_file, "PUSH %d\n", node->val.num);
    return;
}
//--------------------------------------------------
void process_var_value_node(node_t* node, compilation_context* context){
    assert(node);
    assert(context);
    if(get_node_type(node) != VAR){
        printf("error call process_var_node");
        assert(0);
        return;
    }

    char* var_name = node->val.var_name;

    int  ind_of_var = find_var_in_arr_of_var(context, var_name);
    if(ind_of_var < 0){
        printf("variable %s not found\n", var_name);
        assert(0);
        return;
    }

    printf("PUSH %d\n", ind_of_var);
    printf("POP AX\n");
    printf("PSHM [AX]\n");
    // таким образом мы запушили значение нашей переменной в стек

}
//--------------------------------------------------
int find_var_in_arr_of_var(compilation_context* context, const char* var_name){
    assert(context);
    assert(var_name);

    for(int i = 0; i < context->arr_of_var.num_of_vars; i++){
        if(strcmp(var_name, context->arr_of_var.arr[i].name) == 0){
            return i;
        }
    }
    
    return -1;
}
// //--------------------------------------------------
// void process_func_node(compilation_context* context){
//     assert(context);
//     if(context->node->type)


// }
//--------------------------------------------------
void process_op_node(node_t* node, compilation_context* context){
    assert(node);
    assert(context);
    if(get_node_type(node) != OP){
        printf("error call process_op_node");
        return;
    }

    type_of_operation op_type = get_node_op_type(node, context);
    if(op_type == CONNECT_NODE) process_connect_node(node, context);
    if(op_type == ASSIGN) process_assign_node(node, context);
    if(op_type == IF) process_if_node(node, context);
    if(op_type == DECLARATION) process_declaration_node(node, context);
    if(op_type == ADD) process_add_node(node, context);
    if(op_type == SUB) process_sub_node(node, context);
    if(op_type == MUL) process_mul_node(node, context);
    if(op_type == DIV) process_div_node(node, context);
    if(op_type == WHILE) process_while_node(node, context);
    if(op_type == CALL) process_call_node(node, context);

    printf("unknow type of node\n");
    assert(0);
    return;
}
//--------------------------------------------------
void process_connect_node(node_t* node, compilation_context* context){
    assert(node);
    assert(context);

    if(get_node_type(node) != OP || get_node_op_type(node) != CONNECT_NODE){
        printf("error call process_connect_node()");
        assert(0);
        return;
    }

    if(is_node_have_left(node)) from_ast_to_asm(node->left, context);
    if(is_node_have_right(node)) from_ast_to_asm(node->right, context);

    return;
}
//--------------------------------------------------
void process_assign_node(node_t* node, compilation_context* context){
    assert(node);
    assert(context);

    if(get_node_type(node) != OP || get_node_op_type(node) != ASSIGN){
        printf("error call process_assign_node()");
        assert(0);
        return;
    }

    if(is_node_have_left(node)){

    }
    if(is_node_have_right(node)) from_ast_to_asm(node->right, context);

    return;
}
//--------------------------------------------------
type_of_node get_node_type(node_t* node){
    assert(node);
    return node->type;
}
//--------------------------------------------------
type_of_operation get_node_op_type(node_t* node){
    assert(node);
    if(get_node_type(node) != OP){
        printf("error call get_node_op_type()");
        assert(0);
        return (type_of_operation) -1;
    }

    return node->val.oper_type;
}