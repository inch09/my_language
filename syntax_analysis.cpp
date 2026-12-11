
#include "lexical_analysis.cpp"

struct arr_tokens_context{
    arr_of_tokens tokens;
    int ind_in_arr;
};
//const char* IF_word = "if"; // подумать может что-то из дурака там много если
//const char* ASSIGNMENT_word = "="; //
//const char* SEPARATOR_word = ";"; //будет ХОЙ
//----------------------------------------------------------
//const char* arr_func[] = {"+", "-", "*", "/", "pow", "log", "sin", "cos", "tg", "ctg", "arcsin", "arccos", "arctg", "arcctg"};
//const char* arr_unary_func[] = {"sin", "cos", "tg", "ctg", "arcsin", "arccos", "arctg", "arcctg"};
//const char* arr_binary_func[] = {"+", "-", "*", "/", "pow", "log"};
node_t* get_general(arr_tokens_context* context);
node_t* get_add(arr_tokens_context* context);
node_t* get_mul(arr_tokens_context* context);
node_t* get_prior(arr_tokens_context* context);
node_t* get_num(arr_tokens_context* context);
node_t* get_var(arr_tokens_context* context);
node_t* get_func(arr_tokens_context* context);
node_t* get_op(arr_tokens_context* context);
node_t* get_if(arr_tokens_context* context);
node_t* get_assign(arr_tokens_context* context);
node_t* get_declaration(arr_tokens_context* context);
node_t* get_while(arr_tokens_context* context);
node_t* syntax_error(const char* err_description);


int main(){
    FILE* viz_file = fopen("tree.txt", "w");
    assert(viz_file); 

    //char str[1000] = "int;1+(pow(1)(sin(3+1))-1)/2;";
    char* str = create_str_buffer("my_lang_prog.txt");


    str_context context = {};
    context.str = str;

    arr_of_tokens tokens = lexical_analyzis(&context);
    //tree_viz(tokens.arr[0], viz_file);

    arr_tokens_context arr_context = {.tokens = tokens, .ind_in_arr = 0};
    node_t* root = get_general(&arr_context);

    tree_viz(root, viz_file);

    delete_tree(tokens.arr[0]);
    fclose(viz_file);

    return 0;
    return 0;
}
//-----------------------------------------------------------
node_t* get_general(arr_tokens_context* context){
    assert(context);
    context->ind_in_arr = 0;
    if(context->tokens.count_tokens <= 0) return syntax_error("zero tokens");
    if(context->tokens.arr[context->ind_in_arr]->type != OP &&
       context->tokens.arr[context->ind_in_arr]->type != FUNC) return syntax_error("first token is not op or func");

    node_t* global_connect_node = _OP(CONNECT_NODE);
    node_t* current_connect_node = global_connect_node;

    node_t* first_node = NULL;
    if(context->tokens.arr[context->ind_in_arr]->type == FUNC) first_node = get_func(context);
    else first_node = get_op(context);

    set_node_left(global_connect_node, first_node);
    set_node_parent(first_node, global_connect_node);

    while((size_t) context->ind_in_arr < context->tokens.count_tokens){
        node_t* new_connect_node = _OP(CONNECT_NODE);
        set_node_right(current_connect_node, new_connect_node);
        set_node_parent(new_connect_node, current_connect_node);

        node_t* new_node = NULL;
        if(context->tokens.arr[context->ind_in_arr]->type == FUNC) new_node = get_func(context);
        else new_node = get_op(context);
        set_node_left(new_connect_node, new_node);
        set_node_parent(new_node, current_connect_node);

        current_connect_node = new_connect_node;
    }
    return global_connect_node; 
}

//-----------------------------------------------------------
node_t* get_add(arr_tokens_context* context){
    assert(context);
    //if(context->tokens.arr[context->ind_in_arr]->type != OP) return syntax_error("error call get_add()");

    node_t* general_add_node = get_mul(context);
    while(context->tokens.arr[context->ind_in_arr]->val.oper_type == ADD ||
          context->tokens.arr[context->ind_in_arr]->val.oper_type == SUB){

        node_t* op_node = NULL;
        if(context->tokens.arr[context->ind_in_arr]->val.oper_type == ADD) op_node = _OP(ADD);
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
    //if(context->tokens.arr[context->ind_in_arr]->type != OP) return syntax_error("error call get_mul()");

    node_t* general_mul_node = get_prior(context);
    while(context->tokens.arr[context->ind_in_arr]->val.oper_type == MUL ||
          context->tokens.arr[context->ind_in_arr]->val.oper_type == DIV){

        node_t* op_node = NULL;
        if(context->tokens.arr[context->ind_in_arr]->val.oper_type == MUL) op_node = _OP(MUL);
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

    if(context->tokens.arr[context->ind_in_arr]->val.oper_type == OPBRACKET){
        context->ind_in_arr++;
        node_t* add_node = get_add(context);
        if(context->tokens.arr[context->ind_in_arr]->val.oper_type != CLBRACKET) return syntax_error("forget close bracket in prior add_node");
        context->ind_in_arr++;
        return add_node;
    }
    if(context->tokens.arr[context->ind_in_arr]->type == NUM) return get_num(context);
    if(context->tokens.arr[context->ind_in_arr]->type == VAR) return get_var(context);
    if(context->tokens.arr[context->ind_in_arr]->type == FUNC) return get_func(context);


    return syntax_error("unknown type of prior");
}
//-----------------------------------------------------------
node_t* get_num(arr_tokens_context* context){
    assert(context);

    if(context->tokens.arr[context->ind_in_arr]->type != NUM) return syntax_error("error call get_num()");

    node_t* num_node = _NUM(context->tokens.arr[context->ind_in_arr]->val.num);
    context->ind_in_arr++;

    return num_node;
}
//-----------------------------------------------------------
node_t* get_var(arr_tokens_context* context){
    assert(context);

    if(context->tokens.arr[context->ind_in_arr]->type != VAR) return syntax_error("error call get_var()");

    node_t* var_node = _VAR(context->tokens.arr[context->ind_in_arr]->val.var_name);
    context->ind_in_arr++;

    return var_node;
}
//-----------------------------------------------------------
// сделать функция е через массив разных функций;
node_t* get_func(arr_tokens_context* context){
    assert(context);

    if(context->tokens.arr[context->ind_in_arr]->type != FUNC) return syntax_error("error call get_func()");

    //сделать это
    node_t* func_node = _FUNC(context->tokens.arr[context->ind_in_arr]->val.func_name);
    context->ind_in_arr++;

    if(context->tokens.arr[context->ind_in_arr]->type != OP ||
       context->tokens.arr[context->ind_in_arr]->val.oper_type != OPBRACKET) return syntax_error("forget open bracket in condition if");
    context->ind_in_arr++;

    if(context->tokens.arr[context->ind_in_arr]->type != OP ||
       context->tokens.arr[context->ind_in_arr]->val.oper_type != CLBRACKET) return syntax_error("forget close bracket in condition if");
    context->ind_in_arr++;

    if(context->tokens.arr[context->ind_in_arr]->type != OP ||
       context->tokens.arr[context->ind_in_arr]->val.oper_type != SEPAR) return syntax_error("forget separation symbol in func");
    context->ind_in_arr++;

    return func_node;
}
//-----------------------------------------------------------
node_t* get_op(arr_tokens_context* context){
    assert(context);

    if(context->tokens.arr[context->ind_in_arr]->type == VAR) return get_assign(context);

    if(context->tokens.arr[context->ind_in_arr]->type != OP) return syntax_error("it is no operation");
    if(context->tokens.arr[context->ind_in_arr]->val.oper_type == IF) return get_if(context);
    if(context->tokens.arr[context->ind_in_arr]->val.oper_type == DECLARATION) return get_declaration(context);
    if(context->tokens.arr[context->ind_in_arr]->val.oper_type == WHILE) return get_while(context);


    syntax_error("unknown type of oper");
    return NULL;
}
//-----------------------------------------------------------
node_t* get_if(arr_tokens_context* context){
    assert(context);

    if(context->tokens.arr[context->ind_in_arr]->val.oper_type != IF) return syntax_error("error call get_if()");

    node_t* if_node = _OP(IF);
    context->ind_in_arr++;
    
    if(context->tokens.arr[context->ind_in_arr]->type != OP ||
       context->tokens.arr[context->ind_in_arr]->val.oper_type != OPBRACKET) return syntax_error("forget open bracket in condition if");
    context->ind_in_arr++;

    node_t* condition_node = get_add(context);
    if(context->tokens.arr[context->ind_in_arr]->type != OP ||
       context->tokens.arr[context->ind_in_arr]->val.oper_type != CLBRACKET) return syntax_error("forget close bracket in condition if");
    context->ind_in_arr++;

    if(context->tokens.arr[context->ind_in_arr]->type != OP ||
       context->tokens.arr[context->ind_in_arr]->val.oper_type != OPBRACE) return syntax_error("forget open brace in argument if");
    context->ind_in_arr++;

    node_t* arg_if = NULL;
    if(context->tokens.arr[context->ind_in_arr]->type == FUNC) arg_if = get_func(context);
    else arg_if = get_op(context);

    node_t* general_connect_node = _OP(CONNECT_NODE);
    node_t* current_connect_node = general_connect_node;
    link_nodes(if_node, condition_node, general_connect_node);
    set_node_left(general_connect_node, arg_if);
    set_node_parent(arg_if, general_connect_node);


    while(context->tokens.arr[context->ind_in_arr]->val.oper_type != CLBRACE){
        node_t* new_connect_node = _OP(CONNECT_NODE);
        set_node_right(current_connect_node, new_connect_node);
        set_node_parent(new_connect_node, current_connect_node);

        node_t* new_node = NULL;
        if(context->tokens.arr[context->ind_in_arr]->type == FUNC) new_node = get_func(context);
        else new_node = get_op(context);

        set_node_left(new_connect_node, new_node);
        set_node_parent(new_node, new_connect_node);

        current_connect_node = new_connect_node;   
    }

    if(context->tokens.arr[context->ind_in_arr]->type != OP ||
       context->tokens.arr[context->ind_in_arr]->val.oper_type != CLBRACE) return syntax_error("forget close brace in argument if");
    context->ind_in_arr++;


    return if_node;
}
//-----------------------------------------------------------
node_t* get_assign(arr_tokens_context* context){
    assert(context);

    if(context->tokens.arr[context->ind_in_arr]->type != VAR) return syntax_error("error call get_assign()");
    node_t* var_node = get_var(context);
    
    if(context->tokens.arr[context->ind_in_arr]->val.oper_type != ASSIGN) return syntax_error("forget symb of assignment");
    node_t* assign_node = _OP(ASSIGN);
    context->ind_in_arr++;
    printf("<%s>, <%d>\n", var_node->val.var_name, assign_node->val.oper_type);

    node_t* arg_of_assign = get_add(context);
    //printf("arg = %d\n", arg_of_assign->val.num);    
    link_nodes(assign_node, var_node, arg_of_assign);

    if(context->tokens.arr[context->ind_in_arr]->type != OP ||
       context->tokens.arr[context->ind_in_arr]->val.oper_type != SEPAR) return syntax_error("forget separation symbol in assignment");
    context->ind_in_arr++;
    return assign_node;
}
//-----------------------------------------------------------
node_t* get_declaration(arr_tokens_context* context){
    assert(context);

    if(context->tokens.arr[context->ind_in_arr]->val.oper_type != DECLARATION) return syntax_error("error call get_declaration()");
    node_t* declaration_node = _OP(DECLARATION);
    context->ind_in_arr++;

    if(context->tokens.arr[context->ind_in_arr]->type != VAR) return syntax_error("declaration without var");
    node_t* var_node =  get_var(context);

    if(context->tokens.arr[context->ind_in_arr]->type != OP ||
       context->tokens.arr[context->ind_in_arr]->val.oper_type != ASSIGN) return syntax_error("declaration without initialization is prohibited");
    node_t* assign_node = _OP(ASSIGN);
    context->ind_in_arr++;

    node_t* value_of_declaration = get_add(context);
    link_nodes(assign_node, var_node, value_of_declaration);

    set_node_left(declaration_node, assign_node);
    set_node_parent(assign_node, declaration_node);



    if(context->tokens.arr[context->ind_in_arr]->type != OP ||
       context->tokens.arr[context->ind_in_arr]->val.oper_type != SEPAR) return syntax_error("forget separation symbol in declaration");
    context->ind_in_arr++;
    
    return declaration_node;
}
//-----------------------------------------------------------
node_t* get_while(arr_tokens_context* context){
    assert(context);

    if(context->tokens.arr[context->ind_in_arr]->val.oper_type != WHILE) return syntax_error("error call get_while()");

    node_t* while_node = _OP(WHILE);
    context->ind_in_arr++;
    
    if(context->tokens.arr[context->ind_in_arr]->type != OP ||
       context->tokens.arr[context->ind_in_arr]->val.oper_type != OPBRACKET) return syntax_error("forget open bracket in condition while");
    context->ind_in_arr++;

    node_t* condition_node = get_add(context);
    if(context->tokens.arr[context->ind_in_arr]->type != OP ||
       context->tokens.arr[context->ind_in_arr]->val.oper_type != CLBRACKET) return syntax_error("forget close bracket in condition while");
    context->ind_in_arr++;

    if(context->tokens.arr[context->ind_in_arr]->type != OP ||
       context->tokens.arr[context->ind_in_arr]->val.oper_type != OPBRACE) return syntax_error("forget open brace in argument while");
    context->ind_in_arr++;

    node_t* arg_while = NULL;
    if(context->tokens.arr[context->ind_in_arr]->type == FUNC) arg_while = get_func(context);
    else arg_while = get_op(context);

    node_t* general_connect_node = _OP(CONNECT_NODE);
    node_t* current_connect_node = general_connect_node;
    link_nodes(while_node, condition_node, general_connect_node);
    set_node_left(general_connect_node, arg_while);
    set_node_parent(arg_while, general_connect_node);


    while(context->tokens.arr[context->ind_in_arr]->val.oper_type != CLBRACE){
        node_t* new_connect_node = _OP(CONNECT_NODE);
        set_node_right(current_connect_node, new_connect_node);
        set_node_parent(new_connect_node, current_connect_node);

        node_t* new_node = NULL;
        if(context->tokens.arr[context->ind_in_arr]->type == FUNC) new_node = get_func(context);
        else new_node = get_op(context);

        set_node_left(new_connect_node, new_node);
        set_node_parent(new_node, new_connect_node);

        current_connect_node = new_connect_node;   
    }

    if(context->tokens.arr[context->ind_in_arr]->type != OP ||
       context->tokens.arr[context->ind_in_arr]->val.oper_type != CLBRACE) return syntax_error("forget close brace in argument while");
    context->ind_in_arr++;


    return while_node;
}
//-----------------------------------------------------------
node_t* syntax_error(const char* err_description){
    assert(err_description);
    printf("%s\n", err_description);
    assert(0);
    return NULL;
}