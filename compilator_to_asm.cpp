#include "lexical_analysis.cpp"
#include "syntax_analysis.cpp"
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




}
//--------------------------------------------------
int find_var_in_arr_of_var(compilation_context* context, const char* var_name){
    assert(context);
    assert(var_name);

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