#include "lexical_analysis.h"
#include "syntax_analysis.h"
#include "compilator_to_asm.h"
#include "tree_base_func.h"
#include <string.h>
#include <assert.h>
//----------------------------------------------------------
const int ind_ram_for_recurs = 340;
//регистр CX будет отвечать за номер вызова рекурсивной функции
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

    arr_tokens_context arr_context = {.var_arr = context.var_arr, .func_arr = context.func_arr, .tokens = tokens, .ind_in_arr = 0};
    node_t* root = get_general(&arr_context);
    tree_viz(root, viz_file);

    FILE* asm_file = fopen("asm_file.txt", "w");
    assert(asm_file);
    
    compilation_context comp_context = {.arr_of_var = arr_context.var_arr, .arr_of_func = arr_context.func_arr,
                                        .asm_file = asm_file, .count_of_if = 0, .count_of_while = 0};
    from_ast_to_asm(root, &comp_context);


    delete_tree(tokens.arr[0]);
    delete_tree(root);
    fclose(viz_file);
    fclose(asm_file);

    return 0;
}
//----------------------------------------------------------


void from_ast_to_asm(node_t* node, compilation_context* context){
    assert(node);
    assert(context);

    static size_t count_of_start_info = 0;
    if(count_of_start_info == 0){
        //обнуляем CX
        fprintf(context->asm_file, "PUSH 0\n");
        fprintf(context->asm_file, "POPR CX\n");
        //переход на начальную метку
        fprintf(context->asm_file, "JMP start_tag\n");
        count_of_start_info++;
    } 
    
    type_of_node type = get_node_type(node);
    if(type == NUM) process_num_node(node, context);  
    if(type == VAR) process_var_value_node(node, context);
    //if(type == FUNC) process_func_node(node, context);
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

    fprintf(context->asm_file, "PUSH %d\n", (int) node->val.num);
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

    fprintf(context->asm_file, "PUSH %d\n", ind_of_var);
    fprintf(context->asm_file, "POPR AX\n");
    fprintf(context->asm_file, "PSHM [AX]\n");
    // таким образом мы запушили значение нашей переменной в стек

}
//--------------------------------------------------
int find_var_in_arr_of_var(compilation_context* context, const char* var_name){
    assert(context);
    assert(var_name);

    for(size_t i = 0; i < context->arr_of_var.num_of_vars; i++){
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

    type_of_operation op_type = get_node_op_type(node);
    if(op_type == CONNECT_NODE) process_connect_node(node, context);
    else if(op_type == ASSIGN) process_assign_node(node, context);
    else if(op_type == IF) process_if_node(node, context);
    else if(op_type == DECLARATION) process_declaration_node(node, context);
    else if(op_type == CALL) process_call_node(node, context);
    else if(op_type == RETURN) process_return_node(node, context);
    else if(op_type == ADD) process_arithm_op_node(node, context);
    else if(op_type == SUB) process_arithm_op_node(node, context);
    else if(op_type == MUL) process_arithm_op_node(node, context);
    else if(op_type == DIV) process_arithm_op_node(node, context);
    else if(op_type == SQRT) process_sqrt_op_node(node, context);
    else if(op_type == WHILE) process_while_node(node, context);
    else if(op_type == BREAK) process_break_node(node, context);
    else if(op_type == CONTINUE) process_continue_node(node, context);
    else if(op_type == START) process_start_node(node, context);
    else if(op_type == END) process_end_node(node, context);
    else if(op_type == PRINT) process_print_node(node, context);
    else if(op_type == SCAN) process_scan_node(node, context);

    else{
        printf("unknow type of node\n");
        assert(0);
        return;
    }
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

    if(is_node_have_right(node)) from_ast_to_asm(node->right, context);
    else{
        printf("assignment without value\n");
        assert(0);
        return;
    } 

    if(is_node_have_left(node)) assign_value_to_var(node->left, context);
    else{
        printf("assignment without var\n");
        assert(0);
        return;
    } 

    return;
}
//--------------------------------------------------
void process_if_node(node_t* node, compilation_context* context){
    assert(node);
    assert(context);

    if(get_node_type(node) != OP || get_node_op_type(node) != IF){
        printf("error call process_if_node()");
        assert(0);
        return;
    }

    const char* jmp_cond = NULL;
    node_t* comparison_node = node->left;

    if(is_node_have_left(node)){
        if(get_node_type(comparison_node) == OP && get_node_op_type(comparison_node) == GREATER) jmp_cond = "JBE";
        else if(get_node_type(comparison_node) == OP && get_node_op_type(comparison_node) == LESS) jmp_cond = "JAE";
        else if(get_node_type(comparison_node) == OP && get_node_op_type(comparison_node) == EQUAL) jmp_cond = "JNE";
        else{
            printf("unknown type of comparison\n");
            assert(0);
            return;   
        }
        from_ast_to_asm(comparison_node->left, context);
        from_ast_to_asm(comparison_node->right, context);
    }
    else{
        printf("if without condition\n");
        assert(0);
        return;
    } 

    size_t count_of_if = context->count_of_if;
    context->count_of_if++;

    fprintf(context->asm_file, "%s end_of_if_%zu\n", jmp_cond, count_of_if);

    if(is_node_have_right(node)) from_ast_to_asm(node->right, context);
    else{
        printf("if without argument\n");
        assert(0);
        return;
    } 
    
    fprintf(context->asm_file, ":end_of_if_%zu\n", count_of_if);
    return;
}
//--------------------------------------------------
void process_declaration_node(node_t* node, compilation_context* context){
    assert(node);
    assert(context);


    //тут пока без функций
    if(get_node_type(node) != OP || get_node_op_type(node) != DECLARATION){
        printf("error call process_declaration_node()");
        assert(0);
        return;
    }

    node_t* next_node = node->left;
    if(get_node_type(next_node) == OP && get_node_op_type(next_node) == ASSIGN) process_declaration_var(next_node, context);
    else if(get_node_type(next_node) == FUNC) process_declaration_func(next_node, context);
    else{
        printf("unknown type of declaration\n");
        assert(0);
        return;
    }
}
//--------------------------------------------------
void process_declaration_var(node_t* node, compilation_context* context){
    assert(node);
    assert(context);


    if(get_node_type(node) != OP || get_node_op_type(node) != ASSIGN){
        printf("error call process_declaration_var()");
        assert(0);
        return;
    }

    node_t* assign_node = node;

    if(is_node_have_right(assign_node)) from_ast_to_asm(assign_node->right, context);
    else{
        printf("assignment without value\n");
        assert(0);
        return;
    } 

    if(is_node_have_left(assign_node)) assign_value_to_var(assign_node->left, context);
    else{
        printf("assignment without var\n");
        assert(0);
        return;
    } 

    return;
}
//--------------------------------------------------
void process_declaration_func(node_t* node, compilation_context* context){
    assert(node);
    assert(context);


    if(get_node_type(node) != FUNC){
        printf("error call process_declaration_func()");
        assert(0);
        return;
    }


    node_t* func_node = node;
    char* func_name = node->val.func_name;
    bool is_recursive = is_func_recursive(func_node, context, func_name);
    int ind_of_func = find_func_in_arr_of_func(context, func_name);
    
    if(is_recursive){
        context->arr_of_func.arr[ind_of_func].is_recursive = true;
        context->arr_of_func.arr[ind_of_func].count_local_vars = count_local_vars_of_func(func_node, context);
    }
    else context->arr_of_func.arr[ind_of_func].is_recursive = false;

    fprintf(context->asm_file, ":%s\n", func_name);

    if(is_node_have_left(func_node)) from_ast_to_asm(func_node->left, context);
    else{
        printf("problem with body of function %s\n", func_name);
        assert(0);
        return;
    }
    //тут потом будет обработка параметров
    return;
}
//--------------------------------------------------
void process_declaration_recursive(node_t* node, compilation_context* context){
    assert(node);
    assert(context);


    if(get_node_type(node) != FUNC){
        printf("error call process_declaration_func()");
        assert(0);
        return;
    }


    node_t* func_node = node;
    char* func_name = node->val.func_name;
    bool is_recursive = is_func_recursive(func_node, context, func_name);
    if(!is_recursive){
        printf("error call process_recursive_func()\n");
        assert(0);
        return;
    }

    int ind_of_func = find_func_in_arr_of_func(context, func_name);
    int count_param = context->arr_of_func.arr[ind_of_func].count_parameters;
    if(is_recursive) {
        context->arr_of_func.arr[ind_of_func].is_recursive = true;
        context->arr_of_func.arr[ind_of_func].count_local_vars = count_local_vars_of_func(func_node, context);
    }
    else context->arr_of_func.arr[ind_of_func].is_recursive = false;

    fprintf(context->asm_file, ":%s\n", func_name);
    if(count_param == 1 && is_recursive){
        char* param_name = context->arr_of_func.arr[ind_of_func].param_name;
        int ind_of_param = find_var_in_arr_of_var(context, param_name);
        //достаем наше значение из стека
        fprintf(context->asm_file, "PUSH %d\n", ind_of_param);
        fprintf(context->asm_file, "POPR AX\n");
        fprintf(context->asm_file, "POPM [AX]\n");
    }



    if(is_node_have_left(func_node)) from_ast_to_asm(func_node->left, context);
    else{
        printf("problem with body of function %s\n", func_name);
        assert(0);
        return;
    }
    //тут потом будет обработка параметров
    if(is_recursive){
        //уменьшаем счетчик вызовов на один
        fprintf(context->asm_file, "PSHR CX\n");
        fprintf(context->asm_file, "PUSH 1\n");
        fprintf(context->asm_file, "SUB\n");
        fprintf(context->asm_file, "POPR CX\n");
    }
    fprintf(context->asm_file, "RET\n\n");
    return;
}
//--------------------------------------------------
bool is_func_recursive(node_t* node, compilation_context* context, const char* func_name){
    assert(context);
    assert(func_name);
    if(node == NULL) return false;
    
    if(get_node_type(node) == OP &&  get_node_op_type(node) == CALL &&
       strcmp(node->left->val.func_name, func_name) == 0){
        return true;
    }

    bool is_left_recursive = is_func_recursive(node->left, context, func_name);
    if(is_left_recursive) return true;

    bool is_right_recursive = is_func_recursive(node->right, context, func_name);
    if(is_right_recursive) return true;
    
    return false;
}
//--------------------------------------------------
int count_local_vars_of_func(node_t* node, compilation_context* context){
    assert(node);
    assert(context);

    if(get_node_type(node) != FUNC){
        printf("error call count_local_vars_of_func()");
        assert(0);
        return false;
    }   

    int count_vars = 0;
    node_t* current_node = node->left;
    while(true){
        if(current_node == NULL) break;
        if(is_node_have_left(current_node)){
            if(get_node_type(current_node->left) == OP && get_node_op_type(current_node->left) == DECLARATION){
                count_vars++;
            }
        }
        if(is_node_have_right(current_node)) current_node = current_node->right;
        else break;
    }

    printf("count = %d\n", count_vars);
    return count_vars;
}
//--------------------------------------------------
void process_call_node(node_t* node, compilation_context* context){
    assert(node);
    assert(context);

    if(get_node_type(node) != OP || get_node_op_type(node) != CALL){
        printf("error call process_cal_node()\n");
        assert(0);
        return;
    }

    if(get_node_type(node->left) != FUNC){
        printf("call of function without name\n");
        assert(0);
        return;
    }

    fprintf(context->asm_file, "\n");

    node_t* func_node = node->left;
    char* func_name = func_node->val.func_name;

    int  ind_of_func = find_func_in_arr_of_func(context, func_name);
    bool is_recursive = context->arr_of_func.arr[ind_of_func].is_recursive;

    if(is_recursive){
        bool is_ext_call = is_ext_call_recursive(node, context, func_name);
        if(!is_ext_call ) return process_call_recursive(node, context);
         
        fprintf(context->asm_file, "PSHR CX\n");
        fprintf(context->asm_file, "PUSH 1\n");
        fprintf(context->asm_file, "ADD\n");
        fprintf(context->asm_file, "POPR CX\n");
        //увеличиваю СX на один
    }
    if(ind_of_func < 0){
        printf("function %s not found\n", func_name);
        assert(0);
        return;
    }

    if(context->arr_of_func.arr[ind_of_func].count_parameters == 0){        
        fprintf(context->asm_file, "CALL %s\n", func_name);
        fprintf(context->asm_file, "PSHR BX\n"); // пушим значение возвращаемое функцией в стек
        return;
    }

    char* param_name = context->arr_of_func.arr[ind_of_func].param_name;
    int  ind_of_var = find_var_in_arr_of_var(context, param_name);
    if(ind_of_var < 0){
        printf("function %s do not have parameter %s\n",func_name, param_name);
        assert(0);
        return;
    }

    from_ast_to_asm(node->right, context);
    //тут мы присваиваем нашему параметру значение
    fprintf(context->asm_file, "PUSH %d\n", ind_of_var);
    fprintf(context->asm_file, "POPR AX\n");
    fprintf(context->asm_file, "POPM [AX]\n");

    fprintf(context->asm_file, "CALL %s\n", func_name);
    fprintf(context->asm_file, "PSHR BX\n"); // пушим значение возвращаемое функцией в стек
    //тут потом будет вызов с параметрфми!!!!!!!!!!!!!!!!!!!!!!!!!
    return;
}
//--------------------------------------------------
void process_call_recursive(node_t* node, compilation_context* context){
    assert(node);
    assert(context);

    printf("recursive\n");

    node_t* func_node = node->left;
    char* func_name = func_node->val.func_name;

    int  ind_of_func = find_func_in_arr_of_func(context, func_name);
    bool is_recursive = context->arr_of_func.arr[ind_of_func].is_recursive;
    
    if(ind_of_func < 0){
        printf("function %s not found\n", func_name);
        assert(0);
        return;
    }
    if(!is_recursive){
        printf("error call process_recursive_func()\n");
        assert(0);
        return;
    }
    if(context->arr_of_func.arr[ind_of_func].count_parameters == 0){
        printf("A recursive function without parameters is not allowed\n");
        assert(0);
        return; 
    }

    char* param_name = context->arr_of_func.arr[ind_of_func].param_name;
    int ind_of_param = find_var_in_arr_of_var(context, param_name);

    int count_local_vars = context->arr_of_func.arr[ind_of_func].count_local_vars;
    int sum_local_vars_and_params = count_local_vars + context->arr_of_func.arr[ind_of_func].count_parameters;

    node_t* call_node = node;

    //проверка на первый вызов
    //нужно будет потом уникальную метку сделать, сейчас расчитано только на один вызов

    for(int i = 0; i < sum_local_vars_and_params; i++){
        fprintf(context->asm_file, "PUSH %d\n", ind_of_param + i);
        fprintf(context->asm_file, "POPR AX\n");
        fprintf(context->asm_file, "PSHM [AX]\n");
        fprintf(context->asm_file, "POPR DX\n");
        //это я в DX запушил переменную
        fprintf(context->asm_file, "PUSH %d\n", ind_ram_for_recurs);
        fprintf(context->asm_file, "PUSH %d\n", sum_local_vars_and_params);
        fprintf(context->asm_file, "PSHR CX\n");
        fprintf(context->asm_file, "MUL\n");
        fprintf(context->asm_file, "PUSH %d\n", i);
        fprintf(context->asm_file, "ADD\n");
        fprintf(context->asm_file, "ADD\n");
        fprintf(context->asm_file, "POPR AX\n");
        fprintf(context->asm_file, "PSHR DX\n");
        fprintf(context->asm_file, "POPM [AX]\n");
        //это я в оперативку положил переменную с учетом номера вызова функции
    }
    // //присваиваем параметру значение
    // fprintf(context->asm_file, "PUSH %d\n", ind_of_param);
    // fprintf(context->asm_file, "POPR AX\n");
    // fprintf(context->asm_file, "POPM [AX]\n");


    //теперь все переменные локальные лежат в оперативке

    fprintf(context->asm_file, "PSHR CX\n");
    fprintf(context->asm_file, "PUSH 1\n");
    fprintf(context->asm_file, "ADD\n");
    fprintf(context->asm_file, "POPR CX\n");
    //увеличиваю СX на один
    
    from_ast_to_asm(node->right, context);
    //тут мы присваиваем нашему параметру значение
    fprintf(context->asm_file, "PUSH %d\n", ind_of_param);
    fprintf(context->asm_file, "POPR AX\n");
    fprintf(context->asm_file, "POPM [AX]\n");


    fprintf(context->asm_file, "CALL %s\n", func_name);
    fprintf(context->asm_file, "PSHR BX\n");

    return;
}
//--------------------------------------------------
bool is_ext_call_recursive(node_t* node, compilation_context* context, const char* func_name){
    assert(node);
    assert(context);
    assert(func_name);

    if(get_node_type(node) != OP || get_node_op_type(node) != CALL){
         printf("error call is_first_call_func()\n");
        assert(0);
        return false;   
    }

    node_t* current_node = node;
    while(true){
        if(get_node_type(current_node) == FUNC){
            if(strcmp(func_name, current_node->val.func_name) == 0){
                return false;
            }
            return true;
        }

        if(!is_node_have_parent(current_node)) break;
        current_node = current_node->parent;
    }
    return true;
}
//--------------------------------------------------
void process_return_node(node_t* node, compilation_context* context){
    assert(node);
    assert(context);


    if(get_node_type(node) != OP || get_node_op_type(node) != RETURN){
        printf("error call process_return_node()\n");
        assert(0);
        return;
    }

    if(!is_node_have_left(node)){
        printf("function can not have empty return");
        assert(0);
        return;
    }

    node_t* return_func = find_return_function(node);
    if(return_func == NULL){
        printf("call operator RETURN out-of-body functions\n");
        assert(0);
        return;
    } 

    char* ret_func_name = return_func->val.func_name;
    int ind_ret_func = find_func_in_arr_of_func(context, ret_func_name);
    bool is_recursive = context->arr_of_func.arr[ind_ret_func].is_recursive;


    from_ast_to_asm(node->left, context);
    fprintf(context->asm_file, "POPR BX\n"); //возвращаем значение в BX
    if(is_recursive) return process_return_recursive_node(node, context);
    
    fprintf(context->asm_file, "RET\n");

    //тут потом будет вызов с параметрфми!!!!!!!!!!!!!!!!!!!!!!!!!
    return;
}
//--------------------------------------------------
void process_return_recursive_node(node_t* node, compilation_context* context){
    assert(node);
    assert(context);
    
    node_t* return_func = find_return_function(node);
    char* ret_func_name = return_func->val.func_name;
    int ind_ret_func = find_func_in_arr_of_func(context, ret_func_name);
    bool is_recursive = context->arr_of_func.arr[ind_ret_func].is_recursive;
    if(!is_recursive){
        printf("error call process_recursive_func()\n");
        assert(0);
        return;
    }
    


    from_ast_to_asm(node->left, context);
    fprintf(context->asm_file, "POPR BX\n"); //возвращаем значение в BX


    char* param_name = context->arr_of_func.arr[ind_ret_func].param_name;
    int ind_of_param = find_var_in_arr_of_var(context, param_name);

    int count_local_vars = context->arr_of_func.arr[ind_ret_func].count_local_vars;
    int sum_local_vars_and_params = count_local_vars + context->arr_of_func.arr[ind_ret_func].count_parameters;

    //уменьшаем счетчик вызовов на один
    fprintf(context->asm_file, "PSHR CX\n");
    fprintf(context->asm_file, "PUSH 1\n");
    fprintf(context->asm_file, "SUB\n");
    fprintf(context->asm_file, "POPR CX\n");

    for(int i = 0; i < sum_local_vars_and_params; i++){
        fprintf(context->asm_file, "PUSH %d\n", ind_ram_for_recurs);
        fprintf(context->asm_file, "PUSH %d\n", sum_local_vars_and_params);
        fprintf(context->asm_file, "PSHR CX\n");
        // fprintf(context->asm_file, "PUSH 1\n");
        // fprintf(context->asm_file, "SUB\n");
        fprintf(context->asm_file, "MUL\n");
        fprintf(context->asm_file, "PUSH %d\n", i);
        fprintf(context->asm_file, "ADD\n");
        fprintf(context->asm_file, "ADD\n");
        fprintf(context->asm_file, "POPR AX\n");
        //ищу индексы предыдущего стекового фрейма

        //присваиваю переменным предыдущие значение перед вызовом
        fprintf(context->asm_file, "PSHM [AX]\n");
        fprintf(context->asm_file, "PUSH %d\n", ind_of_param + i);
        fprintf(context->asm_file, "POPR AX\n");
        fprintf(context->asm_file, "POPM [AX]\n");

    }    

    fprintf(context->asm_file, "RET\n");

    //тут потом будет вызов с параметрфми!!!!!!!!!!!!!!!!!!!!!!!!!
    return;
}
//--------------------------------------------------
node_t* find_return_function(node_t* node){
    assert(node);

    node_t* current_node = node;
    while(is_node_have_parent(current_node)){
        if(get_node_type(current_node) == FUNC) return current_node;
        current_node = current_node->parent;
    }   

    return NULL;
}
//--------------------------------------------------
int find_func_in_arr_of_func(compilation_context* context, const char* func_name){
    assert(context);
    assert(func_name);

    for(size_t i = 0; i < context->arr_of_func.num_of_functions; i++){
        if(strcmp(func_name, context->arr_of_func.arr[i].name) == 0){
            return i;
        }
    }
    
    return -1;
}
//--------------------------------------------------
void assign_value_to_var(node_t* node, compilation_context* context){
    assert(node);
    assert(context);

    char* var_name = node->val.var_name;
    int  ind_of_var = find_var_in_arr_of_var(context, var_name);
    if(ind_of_var < 0){
        printf("variable %s not found\n", var_name);
        assert(0);
        return;
    }

    fprintf(context->asm_file, "PUSH %d\n", ind_of_var);
    fprintf(context->asm_file, "POPR AX\n");
    fprintf(context->asm_file, "POPM [AX]\n");    
    //здесь предполагается что в стек запушено значение для присваивания
}
//--------------------------------------------------
void process_sqrt_op_node(node_t* node, compilation_context* context){
    assert(node);
    assert(context);

    if(get_node_type(node) != OP  && get_node_op_type(node) != SQRT){
        printf("error call process_sqrt_op_node()");
        assert(0);
        return;
    }

    if(is_node_have_left(node)) from_ast_to_asm(node->left, context);
    else{
        printf("SQRT_OP do not have argument\n");
        assert(0);
    }

    fprintf(context->asm_file, "SQRT\n");

    return;
}
//--------------------------------------------------
void process_arithm_op_node(node_t* node, compilation_context* context){
    assert(node);
    assert(context);

    if(get_node_type(node) != OP){
        printf("error call process_arithm_op_node()");
        assert(0);
        return;
    }

    const char* op_name = NULL;

    if(get_node_op_type(node) == ADD) op_name = "ADD";
    else if(get_node_op_type(node) == SUB) op_name = "SUB";
    else if(get_node_op_type(node) == MUL) op_name = "MUL";
    else if(get_node_op_type(node) == DIV) op_name = "DIV";
    else{
        printf("unknown type of arithm op\n");
        assert(0);
        return;
    }
    

    if(is_node_have_left(node)) from_ast_to_asm(node->left, context);
    else{
        printf("ARITHM_OP node have not left child\n");
        assert(0);
    }

    if(is_node_have_right(node)) from_ast_to_asm(node->right, context);
    else{
        printf("ARITHM_OP have not right child\n");
        assert(0);
    }

    fprintf(context->asm_file, "%s\n", op_name);

    return;
}
//--------------------------------------------------
void process_while_node(node_t* node, compilation_context* context){
    assert(node);
    assert(context);

    if(get_node_type(node) != OP || get_node_op_type(node) != WHILE){
        printf("error call process_while_node()");
        assert(0);
        return;
    }

    
    size_t count_of_while = context->count_of_while;
    context->count_of_while++;

    fprintf(context->asm_file, ":start_of_while_%zu\n", count_of_while);

    const char* jmp_cond = NULL;
    node_t* comparison_node = node->left;

    if(is_node_have_left(node)){
        if(get_node_type(comparison_node) == OP && get_node_op_type(comparison_node) == GREATER) jmp_cond = "JBE";
        else if(get_node_type(comparison_node) == OP && get_node_op_type(comparison_node) == LESS) jmp_cond = "JAE";
        else if(get_node_type(comparison_node) == OP && get_node_op_type(comparison_node) == EQUAL) jmp_cond = "JNE";
        else{
            printf("unknown type of comparison in while\n");
            assert(0);
            return;   
        }
        from_ast_to_asm(comparison_node->left, context);
        from_ast_to_asm(comparison_node->right, context);
    }
    else{
        printf("while without condition\n");
        assert(0);
        return;
    } 

    fprintf(context->asm_file, "%s end_of_while_%zu\n", jmp_cond, count_of_while);

    if(is_node_have_right(node)) from_ast_to_asm(node->right, context);
    else{
        printf("while without argument\n");
        assert(0);
        return;
    } 
    
    fprintf(context->asm_file, "JMP start_of_while_%zu\n", count_of_while);
    fprintf(context->asm_file, ":end_of_while_%zu\n", count_of_while);
    return;

}
//--------------------------------------------------
void process_break_node(node_t* node, compilation_context* context){
    assert(node);
    assert(context);

    if(get_node_type(node) != OP || get_node_op_type(node) != BREAK){
        printf("error call process_break_node()");
        assert(0);
        return;
    }

    node_t* break_cycle = find_break_cycle(node);
    if(break_cycle == NULL){
        printf("call operator WHILE out-of-body cycles\n");
        assert(0);
        return;
    }

    fprintf(context->asm_file, "JMP end_of_while_%zu\n", context->count_of_while - 1);
}
//--------------------------------------------------
node_t* find_break_cycle(node_t* node){
    assert(node);

    node_t* current_node = node;
    while(is_node_have_parent(current_node)){
        if(get_node_type(current_node) == OP && get_node_op_type(current_node) == WHILE) return current_node;
        current_node = current_node->parent;
    }   

    return NULL;
}
//--------------------------------------------------
void process_continue_node(node_t* node, compilation_context* context){
    assert(node);
    assert(context);

    if(get_node_type(node) != OP || get_node_op_type(node) != CONTINUE){
        printf("error call process_continue_node()");
        assert(0);
        return;
    }

    fprintf(context->asm_file, "JMP start_of_while_%zu\n", context->count_of_while - 1);
}
//--------------------------------------------------
void process_start_node(node_t* node, compilation_context* context){
    assert(node);
    assert(context);

    if(get_node_type(node) != OP || get_node_op_type(node) != START){
        printf("error call process_start_node()");
        assert(0);
        return;
    }

    fprintf(context->asm_file, ":start_tag\n");
}
//--------------------------------------------------
void process_end_node(node_t* node, compilation_context* context){
    assert(node);
    assert(context);

    if(get_node_type(node) != OP || get_node_op_type(node) != END){
        printf("error call process_end_node()");
        assert(0);
        return;
    }

    fprintf(context->asm_file, "HLT\n");
}
//--------------------------------------------------
void process_print_node(node_t* node, compilation_context* context){
    assert(node);
    assert(context);

    printf("print\n");

    if(get_node_type(node) != OP || get_node_op_type(node) != PRINT){
        printf("error call process_print_node()");
        assert(0);
        return;
    }

    from_ast_to_asm(node->left, context);
    fprintf(context->asm_file, "OUT\n");
}
//--------------------------------------------------
void process_scan_node(node_t* node, compilation_context* context){
    assert(node);
    assert(context);

    if(get_node_type(node) != OP || get_node_op_type(node) != SCAN){
        printf("error call process_scan_node()");
        assert(0);
        return;
    }

    fprintf(context->asm_file, "IN\n");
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