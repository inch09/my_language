
#include "lexical_analysis.cpp"

#define GETTYPE(context) get_current_node_type(context)
#define GETOPTYPE(context) get_current_oper_type(context)
//----------------------------------------------------------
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
node_t* get_declaration_var(arr_tokens_context* context);
node_t* get_declaration_func(arr_tokens_context* context);
node_t* get_while(arr_tokens_context* context);
node_t* syntax_error(const char* err_description);
//----------------------------------------------------------
type_of_node get_current_node_type(arr_tokens_context* context);
type_of_operation get_current_oper_type(arr_tokens_context* context);
//----------------------------------------------------------

int main(){
    FILE* viz_file = fopen("tree.txt", "w");
    assert(viz_file); 

    //char str[1000] = "int;1+(pow(1)(sin(3+1))-1)/2;";
    char* str = create_str_buffer("my_lang_prog.txt");


    lex_analysis_context context = {};
    context.str = str;
    context.pos = 0;
    variable_arr var_arr = {};
    function_arr func_arr = {};
    var_arr.max_num_of_vars = 1;
    func_arr.max_num_of_functions = 1;
    variable* arr_var = (variable*) calloc(var_arr.max_num_of_vars, sizeof(variable));
    assert(arr_var);
    var_arr.arr = arr_var;
    function* arr_func = (function*) calloc(func_arr.max_num_of_functions, sizeof(function));
    assert(arr_func);
    func_arr.arr = arr_func;
    context.var_arr = var_arr;
    context.func_arr = func_arr;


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
    if(GETTYPE(context) != OP && GETTYPE(context) != FUNC) return syntax_error("first token is not op or func");

    node_t* global_connect_node = _OP(CONNECT_NODE);
    node_t* current_connect_node = global_connect_node;

    node_t* first_node = NULL;
    if(GETTYPE(context) == FUNC) first_node = get_func(context);
    else first_node = get_op(context);

    set_node_left(global_connect_node, first_node);
    set_node_parent(first_node, global_connect_node);

    while((size_t) context->ind_in_arr < context->tokens.count_tokens){
        node_t* new_connect_node = _OP(CONNECT_NODE);
        set_node_right(current_connect_node, new_connect_node);
        set_node_parent(new_connect_node, current_connect_node);

        node_t* new_node = NULL;
        if(GETTYPE(context) == FUNC) new_node = get_func(context);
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
    if(GETTYPE(context) == FUNC) return get_func(context);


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
// сделать функция е через массив разных функций;
node_t* get_func(arr_tokens_context* context){
    assert(context);

    if(GETTYPE(context) != FUNC) return syntax_error("error call get_func()");

    //сделать это
    node_t* func_node = _FUNC(context->tokens.arr[context->ind_in_arr]->val.func_name);
    context->ind_in_arr++;

    // if(GETTYPE(context) != OP || GETOPTYPE(context) != OPBRACKET) return syntax_error("forget open bracket in condition if");
    // context->ind_in_arr++;

    // if(GETTYPE(context) != OP || GETOPTYPE(context) != CLBRACKET) return syntax_error("forget close bracket in condition if");
    // context->ind_in_arr++;

    // if(GETTYPE(context) != OP || GETOPTYPE(context) != SEPAR) return syntax_error("forget separation symbol in func");
    // context->ind_in_arr++;

    return func_node;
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
    if(GETOPTYPE(context) == WHILE) return get_while(context);


    if(GETOPTYPE(context) == CLBRACE) printf("<%d>\n", context->ind_in_arr);
    syntax_error("unknown type of oper");
    return NULL;
}
//-----------------------------------------------------------
node_t* get_if(arr_tokens_context* context){
    assert(context);

    if(GETOPTYPE(context) != IF) return syntax_error("error call get_if()");

    node_t* if_node = _OP(IF);
    context->ind_in_arr++;
    
    if(GETTYPE(context) != OP || GETOPTYPE(context) != OPBRACKET) return syntax_error("forget open bracket in condition if");
    context->ind_in_arr++;

    node_t* condition_node = get_add(context);
    if(GETTYPE(context) != OP || GETOPTYPE(context) != CLBRACKET) return syntax_error("forget close bracket in condition if");
    context->ind_in_arr++;

    if(GETTYPE(context) != OP || GETOPTYPE(context) != OPBRACE) return syntax_error("forget open brace in argument if");
    context->ind_in_arr++;

    node_t* arg_if = NULL;
    if(GETTYPE(context) == FUNC) arg_if = get_func(context);
    else arg_if = get_op(context);

    node_t* general_connect_node = _OP(CONNECT_NODE);
    node_t* current_connect_node = general_connect_node;
    link_nodes(if_node, condition_node, general_connect_node);
    set_node_left(general_connect_node, arg_if);
    set_node_parent(arg_if, general_connect_node);


    while(GETOPTYPE(context) != CLBRACE){
        node_t* new_connect_node = _OP(CONNECT_NODE);
        set_node_right(current_connect_node, new_connect_node);
        set_node_parent(new_connect_node, current_connect_node);

        node_t* new_node = NULL;
        if(GETTYPE(context) == FUNC) new_node = get_func(context);
        else new_node = get_op(context);

        set_node_left(new_connect_node, new_node);
        set_node_parent(new_node, new_connect_node);

        current_connect_node = new_connect_node;   
    }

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

    node_t* arg_of_assign = get_add(context);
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

    node_t* value_of_declaration = get_add(context);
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
    node_t* func_node =  get_func(context);
    link_nodes(declaration_node, func_node, NULL);

    if(GETTYPE(context) != OP || GETOPTYPE(context) != OPBRACKET) return syntax_error("declaration func without open bracket");
    context->ind_in_arr++;
    if(GETTYPE(context) != OP || GETOPTYPE(context) != CLBRACKET) return syntax_error("declaration func without close bracket");
    context->ind_in_arr++;
    if(GETTYPE(context) != OP || GETOPTYPE(context) != OPBRACE) return syntax_error("declaration func without open brace");
    context->ind_in_arr++;

    node_t* global_connect_node = _OP(CONNECT_NODE);
    //тут будет правая лмнковка с аргументами
    link_nodes(func_node, global_connect_node, NULL);
    node_t* current_connect_node = global_connect_node;

    while((GETTYPE(context) == OP && GETOPTYPE(context) != CLBRACE) || GETTYPE(context) == FUNC){
        node_t* node = NULL;
        node_t* new_connect_node = _OP(CONNECT_NODE);
        if(GETTYPE(context) == OP && GETOPTYPE(context) == DECLARATION){
            context->ind_in_arr++;
            if(GETTYPE(context) == FUNC) return syntax_error("You cannot declare a function within the body of another function");
            else context->ind_in_arr--;
        }
        if(GETTYPE(context) == OP) node = get_op(context);
        else node = get_func(context);

        link_nodes(current_connect_node, node, new_connect_node);
        current_connect_node = new_connect_node;
    }

    if(GETTYPE(context) != OP || GETOPTYPE(context) != CLBRACE) return syntax_error("forget close brace in func declaration");
    context->ind_in_arr++;
    
    return declaration_node;
}
//-----------------------------------------------------------
node_t* get_while(arr_tokens_context* context){
    assert(context);

    if(GETOPTYPE(context) != WHILE) return syntax_error("error call get_while()");

    node_t* while_node = _OP(WHILE);
    context->ind_in_arr++;
    
    if(GETTYPE(context) != OP || GETOPTYPE(context) != OPBRACKET) return syntax_error("forget open bracket in condition while");
    context->ind_in_arr++;

    node_t* condition_node = get_add(context);
    if(GETTYPE(context) != OP || GETOPTYPE(context) != CLBRACKET) return syntax_error("forget close bracket in condition while");
    context->ind_in_arr++;

    if(GETTYPE(context) != OP || GETOPTYPE(context) != OPBRACE) return syntax_error("forget open brace in argument while");
    context->ind_in_arr++;

    node_t* arg_while = NULL;
    if(GETTYPE(context) == FUNC) arg_while = get_func(context);
    else arg_while = get_op(context);

    node_t* general_connect_node = _OP(CONNECT_NODE);
    node_t* current_connect_node = general_connect_node;
    link_nodes(while_node, condition_node, general_connect_node);
    set_node_left(general_connect_node, arg_while);
    set_node_parent(arg_while, general_connect_node);


    while(GETOPTYPE(context) != CLBRACE){
        node_t* new_connect_node = _OP(CONNECT_NODE);
        set_node_right(current_connect_node, new_connect_node);
        set_node_parent(new_connect_node, current_connect_node);

        node_t* new_node = NULL;
        if(GETTYPE(context) == FUNC) new_node = get_func(context);
        else new_node = get_op(context);

        set_node_left(new_connect_node, new_node);
        set_node_parent(new_node, new_connect_node);

        current_connect_node = new_connect_node;   
    }

    if(GETTYPE(context) != OP || GETOPTYPE(context) != CLBRACE) return syntax_error("forget close brace in argument while");
    context->ind_in_arr++;


    return while_node;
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