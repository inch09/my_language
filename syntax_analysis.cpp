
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
    if(context->tokens.arr[context->ind_in_arr]->type != OP) return syntax_error("first token is not op");

    node_t* node = get_op(context);
    return node; 
}
// //-----------------------------------------------------------
// node_t* get_E(str_context* context, variable_arr* arr_of_var){
//     assert(context);
//     assert(arr_of_var);

//     node_t* head_node = get_T(context, arr_of_var);
//     while(context->str[context->pos] == '+' || context->str[context->pos] == '-'){
//         int op = context->str[context->pos];
//         context->pos++;
//         node_t* node = get_T(context, arr_of_var);
//         if(op == '+'){
//             node_t* add_node = _ADD();
//             link_nodes(add_node, head_node, node);
//             head_node = add_node;
//         }
//         else{
//             node_t* sub_node = _SUB();
//             link_nodes(sub_node, head_node, node);
//             head_node = sub_node;
//         } 
//     } 
//     return head_node;
// }
// //-----------------------------------------------------------
// node_t* get_T(str_context* context, variable_arr* arr_of_var){
//     assert(context);
//     assert(arr_of_var);

//     node_t* head_node = get_P(context, arr_of_var);
//     while(context->str[context->pos] == '*' || context->str[context->pos] == '/'){
//         int op = context->str[context->pos];
//         context->pos++;
//         node_t* node = get_P(context, arr_of_var);
//         if(op == '*'){
//             node_t* mul_node = _MUL();
//             link_nodes(mul_node, head_node, node);
//             head_node = mul_node;
//         }
//         else{
//             node_t* div_node = _DIV();
//             link_nodes(div_node, head_node, node);
//             head_node = div_node;
//         } 
//     } 
//     return head_node;
// }
// //-----------------------------------------------------------
// node_t* get_P(str_context* context, variable_arr* arr_of_var){
//     assert(context);
//     assert(arr_of_var);
//     if(context->str[context->pos] == '('){
//         context->pos++;
//         node_t* node = get_E(context, arr_of_var);
//         assert(context->str[context->pos] == ')');
//         context->pos++;
//         return node;
//     }
//     else if((context->str[context->pos] >= 'a' && context->str[context->pos] <= 'z') ||
//             (context->str[context->pos] >= 'A' && context->str[context->pos] <= 'Z')){
//         node_t* node = get_F(context, arr_of_var);
//         if(node == NULL) return get_V(context, arr_of_var);
//         return node;
//     }
//     else{
//         return get_N(context, arr_of_var);
//     }
// }
// //-----------------------------------------------------------
// node_t* get_N(str_context* context, variable_arr* arr_of_var){
//     assert(context);
//     assert(arr_of_var);

//     int val = 0;
//     int num_of_trans = 0;
//     while(context->str[context->pos] >= '0' && context->str[context->pos] <= '9'){
//         val = val * 10 + context->str[context->pos] - '0';
//         context->pos++; 
//         num_of_trans++;
//     }
//     if(num_of_trans == 0){
//         syntax_err();
//     }

//     node_t* node = _NUM(val);

//     return node;
// }
// //-----------------------------------------------------------
// node_t* get_V(str_context* context, variable_arr* arr_of_var){
//     assert(context);
//     assert(arr_of_var);

//     const int start_max_len_var = 3;
//     char* variable_name = (char*) calloc(start_max_len_var + 1, sizeof(char));
//     assert(variable_name);
    
//     int max_len_of_var = start_max_len_var;
//     int ind_of_char = 0;
//     while((context->str[context->pos] >= 'a' && context->str[context->pos] <= 'z') ||
//           (context->str[context->pos] >= 'A' && context->str[context->pos] <= 'Z')){
//         if(ind_of_char == max_len_of_var){
//             char* new_ptr = (char*) realloc(variable_name, (max_len_of_var + 1 + start_max_len_var) * sizeof(char));
//             assert(new_ptr);
//             variable_name = new_ptr;
//             max_len_of_var += start_max_len_var;
//         }

//         variable_name[ind_of_char] = context->str[context->pos];
//         context->pos++; 
//         ind_of_char++;
//     }


//     //сделать функцию

//     int code_of_var = -1;
//     for(size_t i = 0; i < arr_of_var->num_of_vars; i++){
//         if(strcmp((arr_of_var->arr)[i].name, variable_name) == 0){
//             code_of_var = i;
//             break;
//         }
//     }

//     if(code_of_var >= 0) return _VAR(code_of_var);

//     variable new_variable = {};
//     new_variable.name = variable_name;

//     variable* ptr = (variable*) realloc(arr_of_var->arr, (arr_of_var->num_of_vars + 1) * sizeof(variable));
//     assert(ptr);
//     arr_of_var->arr = ptr;
//     arr_of_var->num_of_vars++;
//     arr_of_var->arr[arr_of_var->num_of_vars - 1] = new_variable; 

//     printf("NEW VARIABLE!\n");
//     code_of_var = arr_of_var->num_of_vars - 1;

//     return _VAR(code_of_var);
// }
// //-----------------------------------------------------------
// node_t* get_F(str_context* context, variable_arr* arr_of_var){
//     assert(context);
//     assert(arr_of_var);

//     const int start_pos = context->pos;
//     const int start_max_len_func = 10;
//     char* func_name = (char*) calloc(start_max_len_func + 1, sizeof(char));
//     assert(func_name);
    
//     int max_len_of_func = start_max_len_func;
//     int ind_of_char = 0;
//     while((context->str[context->pos] >= 'a' && context->str[context->pos] <= 'z') ||
//           (context->str[context->pos] >= 'A' && context->str[context->pos] <= 'Z')){
//         if(ind_of_char == max_len_of_func){
//             char* new_ptr = (char*) realloc(func_name, (max_len_of_func + 1 + start_max_len_func) * sizeof(char));
//             assert(new_ptr);
//             func_name = new_ptr;
//             max_len_of_func += start_max_len_func;
//         }

//         func_name[ind_of_char] = context->str[context->pos];
//         context->pos++; 
//         ind_of_char++;
//     }

//     int code_of_func = word_is_func(func_name);
//     if(code_of_func < 0){
//         context->pos = start_pos;
//         return NULL;
//     }

//     if(word_is_unary_func(func_name)){
//         node_t* op_node = get_UN_F(context, arr_of_var, (type_of_function) code_of_func);
//         free(func_name);
//         return op_node;
//     }
//     if(word_is_binary_func(func_name)){
//         node_t* op_node = get_BIN_F(context, arr_of_var, (type_of_function) code_of_func);
//         free(func_name);
//         return op_node;
//     }

//     syntax_err();
//     return NULL;

// }
// //-----------------------------------------------------------
// int word_is_func(const char* str){
//     assert(str);

//     int code_of_func = -1;
//     size_t count_func = sizeof(arr_func) / sizeof(arr_func[0]);
//     for(size_t i = 0; i < count_func; i++){
//         if(strcmp(arr_func[i], str) == 0){
//             code_of_func = i;
//             break;
//         }
//     }

//     return code_of_func;
// }
// //-----------------------------------------------------------
// bool word_is_unary_func(const char* str){
//     assert(str);

//     size_t count_func = sizeof(arr_unary_func) / sizeof(arr_unary_func[0]);
//     for(size_t i = 0; i < count_func; i++){
//         if(strcmp(arr_unary_func[i], str) == 0){
//             return true;
//         }
//     }

//     return false;
// }
// //-----------------------------------------------------------
// bool word_is_binary_func(const char* str){
//     assert(str);

//     size_t count_func = sizeof(arr_binary_func) / sizeof(arr_binary_func[0]);
//     for(size_t i = 0; i < count_func; i++){
//         if(strcmp(arr_binary_func[i], str) == 0){
//             return true;
//         }
//     }

//     return false;
// }
// //-----------------------------------------------------------
// node_t* get_UN_F(str_context* context, variable_arr* arr_of_var, type_of_function func_type){
//     assert(context);
//     assert(arr_of_var);

//     if(context->str[context->pos] == '('){
//         node_t* op_node = _FUNC(func_type);
//         context->pos++;
//         node_t* op_argument = get_E(context, arr_of_var);
//         if(context->str[context->pos] != ')') syntax_err();
//         context->pos++;
//         link_nodes(op_node, op_argument, NULL);
//         return op_node;
//     }

//    syntax_err();
//    return NULL;
// }
// //-----------------------------------------------------------
// node_t* get_BIN_F(str_context* context, variable_arr* arr_of_var, type_of_function func_type){
//     assert(context);
//     assert(arr_of_var);

//     if(context->str[context->pos] == '('){
//         node_t* op_node = _FUNC(func_type);

//         context->pos++;
//         node_t* op_argument1 = get_E(context, arr_of_var);
//         if(context->str[context->pos] != ')') syntax_err();        
//         context->pos++;

//         if(context->str[context->pos] != '(') syntax_err();
//         context->pos++;
//         node_t* op_argument2 = get_E(context, arr_of_var);
//         if(context->str[context->pos] != ')') syntax_err();        
//         context->pos++;

//         link_nodes(op_node, op_argument1, op_argument2);
//         return op_node;
//     }

//    syntax_err();
//    return NULL;
// }
// //-----------------------------------------------------------
// node_t* get_ASSIGNMENT(str_context* context, variable_arr* arr_of_var){
//     assert(context);
//     assert(arr_of_var);

//     //int start_pos = context->pos;
//     //нужно проверить что get_V() нахдит переменную
//     node_t* variable_node = get_V(context, arr_of_var);
//     if(variable_node == NULL){
//         return NULL;
//     }


//     bool is_next_word_assignment = is_next_word_like_this(context, ASSIGNMENT_word);
//     if(!is_next_word_assignment){
//         //context->pos = start_pos;
//         return NULL;
//     }

//     node_t* arg_of_assignment = get_E(context, arr_of_var);
//     node_t* assignment_node = _OP(ASSIGN);// dsl
//     link_nodes(assignment_node, variable_node, arg_of_assignment);


//     //проверка завершающего символа
//     return assignment_node;
// }
// //-----------------------------------------------------------
// node_t* get_IF(str_context* context, variable_arr* arr_of_var){
//     assert(context);
//     assert(arr_of_var);

//     //int start_pos = context->pos;

//     bool is_next_word_if = is_next_word_like_this(context, IF_word);
//     if(!is_next_word_if){
//         //context->pos = start_pos;
//         return NULL;
//     }

//     if(context->str[context->pos] == '('){
//         printf("yes1\n");
//         context->pos++;
//         node_t* condition_of_if = get_E(context, arr_of_var);
//         if(context->str[context->pos] != ')'){
//             syntax_err();
//             return NULL;
//         }
//         context->pos++;
//         type_of_operation oper = ASSIGN;
//         node_t* arg_of_if = get_OP(context, arr_of_var, &oper);        
//         node_t* next_op_node = _OP(oper);
//         link_nodes(next_op_node, condition_of_if, arg_of_if);

//         return next_op_node;
//     }

//     //проверка завершающего символа
//     syntax_err();
//     return NULL;
// }




// добавить везде в конце проверку на разделяющий символ!!!!!!!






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

    if(context->tokens.arr[context->ind_in_arr]->val.oper_type == OPBR){
        context->ind_in_arr++;
        node_t* add_node = get_add(context);
        if(context->tokens.arr[context->ind_in_arr]->val.oper_type != CLBR) return syntax_error("forget close bracket in prior add_node");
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
    node_t* var_node = _VAR(context->tokens.arr[context->ind_in_arr]->val.var_name);
    context->ind_in_arr++;

    return var_node;
}
//-----------------------------------------------------------
node_t* get_op(arr_tokens_context* context){
    assert(context);

    //if(context->tokens.arr[context->ind_in_arr]->type != OP) return syntax_error("error call get_op()");

    if(context->tokens.arr[context->ind_in_arr]->val.oper_type == IF) return get_if(context);
    if(context->tokens.arr[context->ind_in_arr]->type == VAR) return get_assign(context);

    syntax_error("unknown type of oper");
    return NULL;
}
//-----------------------------------------------------------
node_t* get_if(arr_tokens_context* context){
    assert(context);

    if(context->tokens.arr[context->ind_in_arr]->val.oper_type != IF) return syntax_error("error call get_if()");

    node_t* if_node = _OP(IF);
    context->ind_in_arr++;
    
    if(context->tokens.arr[context->ind_in_arr]->val.oper_type != OPBR) return syntax_error("forget open bracket in condition if");
    context->ind_in_arr++;
    node_t* condition_node = get_add(context);
    if(context->tokens.arr[context->ind_in_arr]->val.oper_type != CLBR) return syntax_error("forget close bracket in condition if");
    context->ind_in_arr++;

    node_t* arg_if = get_op(context);
    link_nodes(if_node, condition_node, arg_if);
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
    return assign_node;
}
//-----------------------------------------------------------
node_t* syntax_error(const char* err_description){
    assert(err_description);
    printf("%s\n", err_description);
    assert(0);
    return NULL;
}