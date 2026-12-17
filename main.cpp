#include "lexical_analysis.h"
#include "syntax_analysis.h"
#include "compilator_to_asm.h"
#include "tree_base_func.h"
#include <assert.h>

int main(){
    FILE* viz_file = fopen("tree.txt", "w");
    assert(viz_file); 

    char* str = create_str_buffer("my_lang_prog.txt");

    lex_analysis_context context = {.str = str, .pos = 0};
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