#include "dsl.h"
#include "sys\stat.h"
#include "tree_base_func.h"
#include "lexical_analysis.h"
#include <assert.h>
#include <string.h>

struct op_tokens{
    const char* token_name;
    type_of_operation op_type;
};
//-----------------------------------------------------
const op_tokens op_bracket_token = {"(", OPBRACKET};
const op_tokens cl_bracket_token = {")", CLBRACKET};
const op_tokens if_word_token = {"мальчики опять надеются что", IF};
const op_tokens assignment_token = {"=", ASSIGN};
const op_tokens separator_token = {"ХОЙ", SEPAR};
const op_tokens decl_var_token = {"панковал один лишь", DECLARATION};
const op_tokens decl_func_token = {"я придумал как нам быть", DECLARATION};
const op_tokens call_token = {"твой звонок раздастся ночью", CALL};
const op_tokens return_token = {"и обугленный фильтр на пальцах мне оставил", RETURN};
const op_tokens add_token = {"+", ADD};
const op_tokens sub_token = {"-", SUB};
const op_tokens mul_token = {"*", MUL};
const op_tokens div_token = {"/", DIV};
const op_tokens op_brace_token = {"{", OPBRACE};
const op_tokens cl_brace_token = {"}", CLBRACE};
const op_tokens while_token = {"я бы конечно заругался, только", WHILE};
const op_tokens break_token = {"на все плевать", BREAK};
const op_tokens continue_token = {"надо дальше подвигать свои дела", CONTINUE};
const op_tokens start_token = {"<солнце осветило горизонт>", START};
const op_tokens end_token = {"<пора домой>", END};
const op_tokens print_token = {"коню кричал", PRINT};
const op_tokens scan_token = {"слышу вой", SCAN};
const op_tokens greater_token = {"давит на грудь", GREATER};
const op_tokens less_token = {"может встретить на пути", LESS};
const op_tokens equal_token = {"грязный как", EQUAL};
const op_tokens sqrt_token = {"sqrt", SQRT};






//-----------------------------------------------------
const op_tokens arr[] = {op_bracket_token, cl_bracket_token, if_word_token, separator_token, 
                         decl_var_token, decl_func_token, call_token, return_token, add_token, sub_token, 
                         mul_token, div_token, op_brace_token, cl_brace_token, while_token, break_token, 
                         continue_token, start_token, end_token, print_token, scan_token, greater_token,
                         less_token, equal_token, assignment_token, sqrt_token};
//-----------------------------------------------------
const char* start_comment_word = "//"; //потом что-нибудь с сектором газа придумать
const char* end_comment_word = "//";
// //-----------------------------------------------------
// const char* open_bracket = "(";
// const char* close_bracket = ")";
// const char* IF_word = /*"if"*/"мальчики опять надеются что"; 
// const char* ASSIGNMENT_word = "="; //
// const char* SEPARATOR_word = "ХОЙ"; //будет ХОЙ
// const char* DECLARATION_VAR_word = /* "int" */"панковал один лишь"; 
// const char* DECLARATION_FUNC_word = /* "intf" */ "я придумал как нам быть"; 
// const char* CALL_word = /* "call"; */ "твой звонок раздастся ночью";
// const char* RETURN_word = /* "return"; */ "и обугленный фильтр на пальцах мне оставил";
// const char* ADD_word = "+";
// const char* SUB_word = "-";
// const char* MUL_word = "*";
// const char* DIV_word = "/";
// const char* open_brace = "{";  //фигурная скобка
// const char* close_brace = "}"; //фигурная скобка
// const char* WHILE_word = /* "while"; */ "я бы конечно заругался, только";
// const char* BREAK_word = /* "break"; */ "на все плевать";
// const char* CONTINUE_word = /* "continue" */ "надо дальше подвигать свои дела";
// const char* START_word = /* "<start>"; */"<солнце осветило горизонт>";
// const char* END_word = /* "<end>";  */ "<пора домой>";
// const char* print_op = /*"printf"*/"коню кричал"; //голуби своркуют радостно
// const char* scan_op = /* "scanf"; */ "слышу вой";
// const char* greater_word = /* ">"; */ "давит на грудь"; 
// const char* less_word = /* "<" */ "может встретить на пути";
// const char* equal_word = /* "=="; */"грязный как";
// const char* sqrt_op = "sqrt";
//-----------------------------------------------------
const char* arr_func[] = {"pow", "log", "sin", "cos", "tg", "ctg", "arcsin", "arccos", "arctg", "arcctg"};
// const char* arr_unary_func[] = {"sin", "cos", "tg", "ctg", "arcsin", "arccos", "arctg", "arcctg"};
// const char* arr_binary_func[] = {"+", "-", "*", "/", "pow", "log"};
//-----------------------------------------------------
arr_of_tokens lexical_analyzis(lex_analysis_context* context){
    assert(context);

    const size_t start_len_tokens_arr = 10;
    const size_t scale_coeff = 2;
    size_t size_of_tokens_arr = start_len_tokens_arr;
    
    arr_of_tokens tokens = {.arr = NULL, .count_tokens = 0};
    node_t** arr_ptr = (node_t**) calloc(start_len_tokens_arr, sizeof(node_t*)); 
    assert(arr_ptr);
    tokens.arr = arr_ptr;
    tokens.count_tokens = 0;

    //declare_base_funcs(context);

    while(context->str[context->pos] != '\0'){
        node_t* node = NULL; 
        skip_non_signif_symb(context);
        if(context->str[context->pos] == '\0') break;

        if(is_num(context)){
            node = get_number(context);
        } 
        else if(is_oper(context)){
            node = get_oper(context);
            assert(node);
        }
        else if(is_func(context)){
            node = get_function(context);
        }
        else if(is_var(context)){
            node = get_variable(context);
        }
        else{
            printf("<%d>\n", context->pos);
            syntax_err(context);
            break;
        }
        assert(node);

        if(tokens.count_tokens == size_of_tokens_arr){
            node_t** new_arr_ptr = (node_t**) realloc(tokens.arr, size_of_tokens_arr * scale_coeff * sizeof(node_t*));
            assert(new_arr_ptr);
            tokens.arr = new_arr_ptr;
            size_of_tokens_arr *= scale_coeff;
        }

        tokens.arr[tokens.count_tokens] = node;
        assert(tokens.arr[0]);
        tokens.count_tokens++;
    }

    // for debug
    for(size_t i = 0; i < tokens.count_tokens - 1; i++){
        printf("i = %zu\n", i);
        assert(tokens.arr[i]);
        link_nodes(tokens.arr[i], NULL, tokens.arr[i+1]);
    }


    return tokens;
}
// //-----------------------------------------------------
// void declare_base_funcs(lex_analysis_context* context){
//     assert(context);
//     //потом массив стандратных функций будет легко обрабатывать
//     declare_one_func(context, print_func, 1);
//     declare_one_func(context, scan_func, 0);
// }
// //-----------------------------------------------------
// void declare_one_func(lex_analysis_context* context, const char* base_func_name, int count_param){
//     assert(context);
//     assert(base_func_name);

//     size_t name_len = strlen(base_func_name);
//     char* func_name = (char*) calloc(name_len + 1, sizeof(char));
//     assert(func_name);

//     for(size_t i = 0; i < name_len; i++){
//         func_name[i] = base_func_name[i];
//     }
//     int ind_new_func = add_new_func(context, func_name);
//     context->func_arr.arr[ind_new_func].count_parameters = count_param;
// }
//-----------------------------------------------------
bool is_num(lex_analysis_context* context){
    assert(context);
    char our_symb = context->str[context->pos];
    return (our_symb >= '0' && our_symb <= '9');
}
//-----------------------------------------------------
node_t* get_number(lex_analysis_context* context){
    assert(context);
    int value = 0;
    while(context->str[context->pos] >= '0' &&
          context->str[context->pos] <= '9'){
        value = value * 10 + context->str[context->pos] - '0';
        context->pos++;
    }
    return _NUM(value);
}
//-----------------------------------------------------
//-----------------------------------------------------
bool is_func(lex_analysis_context* context){
    assert(context);
    int start_pos = context->pos;
    if(!is_alpha(context->str[start_pos])) return false;
    while(context->str[context->pos] != '\0'){
        if(!is_alpha(context->str[context->pos]) && !is_digit(context->str[context->pos])) break;
        context->pos++;
    }

    skip_non_signif_symb(context);
    if(!is_next_word_like_this(context, op_bracket_token.token_name)){
        context->pos = start_pos;
        return false;
    }

    context->pos = start_pos;
    //нужно добавить оператор инициализатор переменной
    return true;
}
//-----------------------------------------------------
char* get_func_name(lex_analysis_context* context){
    assert(context);

    int copy_pos = context->pos;
    int size_func_name = 0;
    while(context->str[copy_pos] != '\0'){
        if(!is_alpha(context->str[copy_pos]) && !is_digit(context->str[copy_pos])) break;
        copy_pos++;
        size_func_name++;
    }

    char* func_name = (char*) calloc(size_func_name + 1, sizeof(char));
    assert(func_name);

    for(int i = 0; i < size_func_name; i++){
        func_name[i] = context->str[context->pos];
        context->pos++;
    }

    return func_name;
}
//-----------------------------------------------------
node_t* get_function(lex_analysis_context* context){
    assert(context);
    
    char* func_name = get_func_name(context); 
    if(!is_there_func_in_func_arr(context, func_name)){
        printf("function %s was not declared\n", func_name);
        free(func_name);
        assert(0);
        return NULL;
    }
    return _FUNC(func_name);
}
//-----------------------------------------------------
bool is_oper(lex_analysis_context* context){
    assert(context);
    int start_pos = context->pos;

    size_t len_op_arr = sizeof(arr) / sizeof(arr[0]);
    for(size_t i = 0; i < len_op_arr; i++){
        if(is_next_word_like_this(context, arr[i].token_name)){
            context->pos = start_pos;
            return true;
        }
    }
    context->pos = start_pos;
    return false;

    //bool is_oper = false;
    // if(is_next_word_like_this(context, open_bracket)) is_oper = true;
    // if(is_next_word_like_this(context, close_bracket)) is_oper = true;
    // if(is_next_word_like_this(context, IF_word)) is_oper = true;
    // if(is_next_word_like_this(context, SEPARATOR_word)) is_oper = true;
    // if(is_next_word_like_this(context, DECLARATION_VAR_word)) is_oper = true;
    // if(is_next_word_like_this(context, DECLARATION_FUNC_word)) is_oper = true;
    // if(is_next_word_like_this(context, CALL_word)) is_oper = true;
    // if(is_next_word_like_this(context, RETURN_word)) is_oper = true;
    // if(is_next_word_like_this(context, ADD_word)) is_oper = true;
    // if(is_next_word_like_this(context, SUB_word)) is_oper = true;
    // if(is_next_word_like_this(context, MUL_word)) is_oper = true;
    // if(is_next_word_like_this(context, DIV_word)) is_oper = true;
    // if(is_next_word_like_this(context, open_brace)) is_oper = true;
    // if(is_next_word_like_this(context, close_brace)) is_oper = true;
    // if(is_next_word_like_this(context, WHILE_word)) is_oper = true;
    // if(is_next_word_like_this(context, BREAK_word)) is_oper = true;
    // if(is_next_word_like_this(context, CONTINUE_word)) is_oper = true;
    // if(is_next_word_like_this(context, START_word)) is_oper = true;
    // if(is_next_word_like_this(context, END_word)) is_oper = true;
    // if(is_next_word_like_this(context, print_op)) is_oper = true;
    // if(is_next_word_like_this(context, scan_op)) is_oper = true;
    // if(is_next_word_like_this(context, greater_word)) is_oper = true;
    // if(is_next_word_like_this(context, less_word)) is_oper = true;
    // if(is_next_word_like_this(context, equal_word)) is_oper = true;
    // if(is_next_word_like_this(context, ASSIGNMENT_word)) is_oper = true;
    // if(is_next_word_like_this(context, sqrt_op)) is_oper = true;

    //TODO убрать эти ифы!!!!!!!!!


    // context->pos = start_pos;
    // printf("is oper = %d\n", is_oper);
    // return is_oper;
}
//-----------------------------------------------------
node_t* get_oper(lex_analysis_context* context){
    assert(context);
    int start_pos = context->pos;

    size_t len_op_arr = sizeof(arr) / sizeof(arr[0]);
    for(size_t i = 0; i < len_op_arr; i++){
        if(is_next_word_like_this(context, arr[i].token_name)){
            if(strcmp(arr[i].token_name, decl_var_token.token_name) == 0){ 
                context->pos = start_pos;
                return get_decl_var(context);
            }
            if(strcmp(arr[i].token_name, decl_func_token.token_name) == 0){
                context->pos = start_pos;
                return get_decl_func(context);
            }
            return _OP(arr[i].op_type);
        }
    }
    return NULL;
    // if(is_next_word_like_this(context, open_bracket)) return _OP(OPBRACKET);
    // if(is_next_word_like_this(context, close_bracket)) return _OP(CLBRACKET);
    // if(is_next_word_like_this(context, IF_word)) return _OP(IF);
    // if(is_next_word_like_this(context, SEPARATOR_word)) return _OP(SEPAR);
    // if(is_next_word_like_this(context, DECLARATION_VAR_word)){
    //     context->pos = start_pos;
    //     return get_decl_var(context);
    // }
    // if(is_next_word_like_this(context, DECLARATION_FUNC_word)){
    //     context->pos = start_pos;
    //     return get_decl_func(context);
    // }
    // if(is_next_word_like_this(context, CALL_word)) return _OP(CALL);
    // if(is_next_word_like_this(context, RETURN_word)) return _OP(RETURN);
    // if(is_next_word_like_this(context, ADD_word)) return _OP(ADD);
    // if(is_next_word_like_this(context, SUB_word)) return _OP(SUB);
    // if(is_next_word_like_this(context, MUL_word)) return _OP(MUL);
    // if(is_next_word_like_this(context, DIV_word)) return _OP(DIV);
    // if(is_next_word_like_this(context, open_brace)) return _OP(OPBRACE);
    // if(is_next_word_like_this(context, close_brace)) return _OP(CLBRACE);
    // if(is_next_word_like_this(context, WHILE_word)) return _OP(WHILE);
    // if(is_next_word_like_this(context, BREAK_word)) return _OP(BREAK);
    // if(is_next_word_like_this(context, CONTINUE_word)) return _OP(CONTINUE);
    // if(is_next_word_like_this(context, START_word)) return _OP(START);
    // if(is_next_word_like_this(context, END_word)) return _OP(END);
    // if(is_next_word_like_this(context, print_op)) return _OP(PRINT);
    // if(is_next_word_like_this(context, scan_op)) return _OP(SCAN);
    // if(is_next_word_like_this(context, greater_word)) return _OP(GREATER);
    // if(is_next_word_like_this(context, less_word)) return _OP(LESS);
    // if(is_next_word_like_this(context, equal_word)) return _OP(EQUAL);
    // if(is_next_word_like_this(context, ASSIGNMENT_word)) return _OP(ASSIGN);
    // if(is_next_word_like_this(context, sqrt_op)) return _OP(SQRT);


    return NULL;
}
//-----------------------------------------------------
node_t* get_decl_var(lex_analysis_context* context){
    assert(context);

    //int start_pos = context->pos;
    if(!is_next_word_like_this(context, decl_var_token.token_name)){
        printf("error call get_decl_var()\n");
        assert(0);
        return NULL;
    }

    skip_non_signif_symb(context);
    if(!is_var(context)){
        printf("error call get_decl_var()\n");
        assert(0);
        return NULL;
    }
    

    int rememb_pos = context->pos;
    char* var_name = get_variable_name(context);
    context->pos = rememb_pos;
    add_new_var(context, var_name);

    return _OP(DECLARATION);
}
//-----------------------------------------------------
node_t* get_decl_func(lex_analysis_context* context){
    assert(context);

    //int start_pos = context->pos;
    if(!is_next_word_like_this(context, decl_func_token.token_name)){
        printf("error call get_decl_func()\n");
        assert(0);
        return NULL;
    }

    skip_non_signif_symb(context);
    if(!is_func(context)){
        printf("error call get_decl_func()\n");
        assert(0);
        return NULL;
    }
    

    int rememb_pos = context->pos;
    char* func_name = get_func_name(context);
    context->pos = rememb_pos;
    add_new_func(context, func_name);

    return _OP(DECLARATION);
}
//-----------------------------------------------------
bool is_var(lex_analysis_context* context){
    assert(context);
    int start_pos = context->pos;
    if(!is_alpha(context->str[start_pos])) return false;
    while(context->str[context->pos] != '\0'){
        if(!is_alpha(context->str[context->pos]) && !is_digit(context->str[context->pos])) break;
        context->pos++;
    }

    skip_non_signif_symb(context);
    if(is_next_word_like_this(context, op_bracket_token.token_name)){
        context->pos = start_pos;
        return false;
    }

    context->pos = start_pos;
    //нужно добавить оператор инициализатор переменной
    return true;
}

//-----------------------------------------------------
char* get_variable_name(lex_analysis_context* context){
    assert(context);

    int copy_pos = context->pos;
    int size_var_name = 0;
    while(context->str[copy_pos] != '\0'){
        if(!is_alpha(context->str[copy_pos]) && !is_digit(context->str[copy_pos])) break;
        copy_pos++;
        size_var_name++;
    }

    char* var_name = (char*) calloc(size_var_name + 1, sizeof(char));
    assert(var_name);

    for(int i = 0; i < size_var_name; i++){
        var_name[i] = context->str[context->pos];
        context->pos++;
    }

    return var_name;
}
//-----------------------------------------------------
node_t* get_variable(lex_analysis_context* context){
    assert(context);

    char* var_name = get_variable_name(context); 
    if(!is_there_var_in_var_arr(context, var_name)){
        printf("variable %s was not declared\n", var_name);
        free(var_name);
        assert(0);
        return NULL;
    }
    return _VAR(var_name);
}

//-----------------------------------------------------
void skip_non_signif_symb(lex_analysis_context* context){
    assert(context);

    while(true){
        bool spaces_and_newlines = skip_whitespaces_and_newlines(context);
        bool comments = skip_comments(context);
        if(!spaces_and_newlines && !comments) break;
    }

}
//-----------------------------------------------------
bool skip_whitespaces_and_newlines(lex_analysis_context* context){
    assert(context);

    bool is_there_space_or_newline = false;
    while(context->str[context->pos] == ' ' || context->str[context->pos] == '\n'){
        context->pos++;
        is_there_space_or_newline = true;
    }
    return is_there_space_or_newline;
}
//-----------------------------------------------------
bool skip_comments(lex_analysis_context* context){
    assert(context);

    int start_pos = context->pos;
    bool is_there_comment = false;
    if(is_next_word_like_this(context, start_comment_word)){
        int symb_in_comm = 0;
        is_there_comment = true;
        // fix comments
        while(!is_next_word_like_this(context, end_comment_word) /* && context->str[context->pos] != '\n' */){
            context->pos++;
            symb_in_comm++;
            if(symb_in_comm > 100){ //тут потом просто проверка на завершуюший символ нужна, пока так чтобы бесконечного цикла не было
                context->pos = start_pos;
                syntax_err(context);
            }
        }
    }
    return is_there_comment;
}
//----------------------------------------------------------------------------
char* create_str_buffer(const char* file_name){
    assert(file_name);

    FILE* file_ptr = fopen(file_name, "r");
    assert(file_ptr);

    size_t full_file_size = get_file_size(file_name);
    char* str_buf = (char*) calloc(full_file_size + 1, sizeof(char));
    assert(str_buf);

    size_t real_file_size = fread(str_buf, sizeof(char), full_file_size, file_ptr);
    str_buf = (char*) realloc(str_buf, real_file_size * sizeof(char));
    assert(str_buf);

    fclose(file_ptr);

    return str_buf;
}
//----------------------------------------------------------------------------
size_t get_file_size(const char* file_name){
    assert(file_name);

    struct stat file_info = {};
    stat(file_name, &file_info);
    return file_info.st_size;
}
//----------------------------------------------------------------------------
bool is_alpha(char c){
    bool is_alpha = false;
    if((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) is_alpha = true;
    return is_alpha;
}
//----------------------------------------------------------------------------
bool is_digit(char c){
    bool is_digit = false;
    if(c >= '0' && c <= '9') is_digit = true;
    return is_digit;
}
//-----------------------------------------------------------
bool is_next_word_like_this(lex_analysis_context* context, const char* word_of_interest){
    assert(context);
    assert(word_of_interest);

    int start_pos = context->pos;
    size_t len_of_interest_word = strlen(word_of_interest);
    bool is_next_word_interest = true;
    for(size_t i = 0; i < len_of_interest_word; i++){
        if(context->str[context->pos] != word_of_interest[i]){
            is_next_word_interest = false;
            break;
        }
        context->pos++;
    }

    if(!is_next_word_interest){
        context->pos = start_pos;
        return false;
    }

    char our_symb = context->str[context->pos];
    assert(context->pos > 0);
    char prev_symb = context->str[context->pos - 1]; // этот иф снизу надо получше переписать. он проверяет, что мы по ошибке не проверили только часть слова. то есть не будет совпадения sin и sinduk
    if(((our_symb >= '0' && our_symb <= '9') || (our_symb >= 'a' && our_symb <= 'z') || (our_symb >= 'A' && our_symb <= 'Z')) &&
       ((prev_symb >= '0' && prev_symb <= '9') || (prev_symb >= 'a' && our_symb <= 'z') ||(prev_symb >= 'A' && prev_symb <= 'Z'))){
        context->pos = start_pos;
        return false;
    } 

    printf("true\n");
    return true;
}
//-----------------------------------------------------------
void add_new_var(lex_analysis_context* context, char* var_name){
    assert(context);
    assert(var_name);


    if(context->var_arr.max_num_of_vars == 0) context->var_arr.max_num_of_vars++;
    const size_t scale_coeff = 2;

    for(size_t i = 0; i < context->var_arr.num_of_vars; i++){
        if(strcmp(var_name, context->var_arr.arr[i].name) == 0){
            printf("the variable %s has already been declared\n", var_name);
            free(var_name);
            assert(0);
            return;
        }
    }

    if(context->var_arr.max_num_of_vars == context->var_arr.num_of_vars){
        variable* new_arr_ptr = (variable*) realloc(context->var_arr.arr, scale_coeff * context->var_arr.num_of_vars * sizeof(variable));
        assert(new_arr_ptr);
        context->var_arr.arr = new_arr_ptr;
        context->var_arr.max_num_of_vars *= scale_coeff;
    }

    variable new_var = {.name = var_name, .value = 0, .ind_in_ram = 0};
    context->var_arr.arr[context->var_arr.num_of_vars] = new_var;
    context->var_arr.num_of_vars++;

    return;
}
//-----------------------------------------------------------
int add_new_func(lex_analysis_context* context, char* func_name){
    assert(context);
    assert(func_name);

    if(context->func_arr.max_num_of_functions == 0) context->func_arr.max_num_of_functions++;
    const size_t scale_coeff = 2;

    for(size_t i = 0; i < context->func_arr.num_of_functions; i++){
        if(strcmp(func_name, context->func_arr.arr[i].name) == 0){
            printf("the function %s has already been declared\n", func_name);
            free(func_name);
            assert(0);
            return -1;
        }
    }

    if(context->func_arr.max_num_of_functions == context->func_arr.num_of_functions){
        function* new_arr_ptr = (function*) realloc(context->func_arr.arr, scale_coeff * context->func_arr.num_of_functions * sizeof(function));
        assert(new_arr_ptr);
        context->func_arr.arr = new_arr_ptr;
        context->func_arr.max_num_of_functions *= scale_coeff;
    }

    function new_func = {.name = func_name, .param_name = NULL, .count_parameters = 0, .count_local_vars = 0, .is_recursive = false};
    int ind_new_func = context->func_arr.num_of_functions;
    context->func_arr.arr[ind_new_func] = new_func;
    context->func_arr.num_of_functions++;

    return ind_new_func;
}
//-----------------------------------------------------------
bool is_there_var_in_var_arr(lex_analysis_context* context, const char* var_name){
    assert(context);
    assert(var_name);

    bool is_there = false;
    for(size_t i = 0; i < context->var_arr.num_of_vars; i++){
        if(strcmp(var_name, context->var_arr.arr[i].name) == 0){
            is_there = true;
            break;
        }
    }

    return is_there;
}
//-----------------------------------------------------------
bool is_there_func_in_func_arr(lex_analysis_context* context, const char* func_name){
    assert(context);
    assert(func_name);

    bool is_there = false;
    for(size_t i = 0; i < context->func_arr.num_of_functions; i++){
        if(strcmp(func_name, context->func_arr.arr[i].name) == 0){
            is_there = true;
            break;
        }
    }

    return is_there;
}
//-----------------------------------------------------------
int syntax_err(lex_analysis_context* context){
    printf("<%s>, %d\n", context->str, context->pos);
    for(int i = 0; i < context->pos; i++){
        printf(" ");
    }
    printf("^\n");
    assert(strcmp("syntax error in string", "0") == 0);
    return 0;
}