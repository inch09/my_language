#include <stdio.h>
#include <assert.h>
#include "defines.h"
#include "dsl.h"
#include "parser.h"
#include "tree_base_func.h"
//-----------------------------------------------------
struct arr_of_tokens{
    node_t** arr;
    size_t count_tokens;
};
//-----------------------------------------------------
const char* start_comment_word = "//"; //потом что-нибудь с сектором газа придумать
const char* end_comment_word = "//";
//-----------------------------------------------------
const char* open_bracket = "(";
const char* close_bracket = ")";
const char* IF_word = "if"; // подумать может что-то из дурака там много если
const char* ASSIGNMENT_word = "="; //
const char* SEPARATOR_word = ";"; //будет ХОЙ
const char* DECLARATION_word = "int"; //что-нибудь тоже из сектора
//-----------------------------------------------------
const char* arr_func[] = {"+", "-", "*", "/", "pow", "log", "sin", "cos", "tg", "ctg", "arcsin", "arccos", "arctg", "arcctg"};
const char* arr_unary_func[] = {"sin", "cos", "tg", "ctg", "arcsin", "arccos", "arctg", "arcctg"};
const char* arr_binary_func[] = {"+", "-", "*", "/", "pow", "log"};
//-----------------------------------------------------
arr_of_tokens lexical_analyzis(str_context* context, variable_arr* arr_of_var);
bool is_num(str_context* context);
node_t* get_num(str_context* context);
bool is_func(str_context* context);
node_t* get_func(str_context* context);
bool is_oper(str_context* context);
node_t* get_oper(str_context* context);
bool is_var(str_context* context, variable_arr* arr_of_var);
node_t* get_var(str_context* context, variable_arr* arr_of_var);
//-----------------------------------------------------
void skip_non_signif_symb(str_context* context);
bool skip_whitespaces(str_context* context);
bool skip_comments(str_context* context);
//-----------------------------------------------------
void skip_non_signif_symb(str_context* context);
bool skip_whitespaces(str_context* context);
bool skip_comments(str_context* context);
//-----------------------------------------------------
int main(){
    FILE* viz_file = fopen("tree.txt", "w");
    assert(viz_file); 

    char str[1000] = "int;1+(pow(1)(sin(3+1))-1)/2;";

    variable_arr arr_of_var = {};
    variable x = {.name = "x", .value = 0};
    variable arr[1] = {x}; 
    arr_of_var.arr = arr; 
    arr_of_var.num_of_vars = 1;
    str_context context = {};
    context.str = str;

    arr_of_tokens tokens = lexical_analyzis(&context, &arr_of_var);
    tree_viz(tokens.arr[0], viz_file, &arr_of_var);

    delete_tree(tokens.arr[0]);
    fclose(viz_file);

    return 0;
}
//-----------------------------------------------------
arr_of_tokens lexical_analyzis(str_context* context, variable_arr* arr_of_var){
    assert(context);
    assert(arr_of_var);

    const size_t start_len_tokens_arr = 10;
    const size_t scale_coeff = 2;
    size_t size_of_tokens_arr = start_len_tokens_arr;
    
    arr_of_tokens tokens = {.arr = NULL, .count_tokens = 0};
    node_t** arr_ptr = (node_t**) calloc(start_len_tokens_arr, sizeof(node_t*)); 
    assert(arr_ptr);
    tokens.arr = arr_ptr;

    size_t count_of_tokens = 0;

    while(context->str[context->pos] != '\0'){
        node_t* node = NULL; 
        skip_non_signif_symb(context);
        if(is_num(context)){
            printf("10\n");
            node = get_num(context);
        } 
        else if(is_func(context)){
            printf("11\n");
            node = get_func(context);
        }
        else if(is_oper(context)){
            printf("12\n");
            node = get_oper(context);
        }
        else if(is_var(context, arr_of_var)){
            printf("13\n");
            node = get_var(context, arr_of_var);
        }
        else{
            syntax_err(context);
            break;
        }
        assert(node);

        if(count_of_tokens == size_of_tokens_arr){
            node_t** new_arr_ptr = (node_t**) realloc(tokens.arr, size_of_tokens_arr * scale_coeff * sizeof(node_t*));
            assert(new_arr_ptr);
            tokens.arr = new_arr_ptr;
            size_of_tokens_arr *= scale_coeff;
        }

        tokens.arr[count_of_tokens] = node;
        assert(tokens.arr[0]);
        count_of_tokens++;
    }

    // for debug
    for(size_t i = 0; i < count_of_tokens - 1; i++){
        printf("i = %d\n", i);
        assert(tokens.arr[i]);
        link_nodes(tokens.arr[i], NULL, tokens.arr[i+1]);
    }

    return tokens;
}
//-----------------------------------------------------
bool is_num(str_context* context){
    assert(context);
    char our_symb = context->str[context->pos];
    return (our_symb >= '0' && our_symb <= '9');
}
//-----------------------------------------------------
node_t* get_num(str_context* context){
    assert(context);
    int value = 0;
    while(context->str[context->pos] >= '0' &&
          context->str[context->pos] <= '9'){
        value += value * 10 + context->str[context->pos] - '0';
        context->pos++;
    }
    return _NUM(value);
}
//-----------------------------------------------------
bool is_func(str_context* context){
    assert(context);
    int start_pos = context->pos;
    size_t count_of_func = sizeof(arr_func) / sizeof(arr_func[0]);
    for(size_t i = 0; i < count_of_func; i++){
        if(is_next_word_like_this(context, arr_func[i])){
            context->pos = start_pos;
            return true;
        }
    }
    return false;
}

//-----------------------------------------------------
node_t* get_func(str_context* context){
    assert(context);
    size_t count_of_func = sizeof(arr_func) / sizeof(arr_func[0]);
    for(size_t i = 0; i < count_of_func; i++){
        if(is_next_word_like_this(context, arr_func[i])){
            return _FUNC((type_of_function) i);
        }
    }
    return NULL;
}
//-----------------------------------------------------
bool is_oper(str_context* context){
    assert(context);
    int start_pos = context->pos;

    printf("symb = <%c>\n", context->str[context->pos]);

    bool is_oper = false;
    if(is_next_word_like_this(context, open_bracket)) is_oper = true;
    if(is_next_word_like_this(context, close_bracket)) is_oper = true;
    if(is_next_word_like_this(context, IF_word)) is_oper = true;
    if(is_next_word_like_this(context, ASSIGNMENT_word)) is_oper = true;
    if(is_next_word_like_this(context, SEPARATOR_word)) is_oper = true;
    if(is_next_word_like_this(context, DECLARATION_word)) is_oper = true;

    context->pos = start_pos;
    printf("is oper = %d\n", is_oper);
    return is_oper;
}
//-----------------------------------------------------
node_t* get_oper(str_context* context){
    assert(context);
    // int start_pos = context->pos;

    if(is_next_word_like_this(context, open_bracket)) return _OP(OPBR);
    if(is_next_word_like_this(context, close_bracket)) return _OP(CLBR);
    if(is_next_word_like_this(context, IF_word)) return _OP(IF);
    if(is_next_word_like_this(context, ASSIGNMENT_word)) return _OP(ASSIGN);
    if(is_next_word_like_this(context, SEPARATOR_word)) return _OP(SEPAR);
    if(is_next_word_like_this(context, DECLARATION_word)) return _OP(DECLARATION);

    return NULL;
}
//-----------------------------------------------------
bool is_var(str_context* context, variable_arr* arr_of_var){
    assert(context);
    int start_pos = context->pos;
    for(size_t i = 0; i < arr_of_var->num_of_vars; i++){
        if(is_next_word_like_this(context, (arr_of_var->arr)[i].name)){
            context->pos = start_pos;
            return true;
        }
    }
    //нужно добавить оператор инициализатор переменной
    return false;
}

//-----------------------------------------------------
node_t* get_var(str_context* context, variable_arr* arr_of_var){
    assert(context);
    for(size_t i = 0; i < arr_of_var->num_of_vars; i++){
        if(is_next_word_like_this(context, (arr_of_var->arr)[i].name)){
            return _VAR(i);
        }
    }
    return NULL;
}

//-----------------------------------------------------
void skip_non_signif_symb(str_context* context){
    assert(context);

    while(true){
        bool spaces = skip_whitespaces(context);
        bool comments = skip_comments(context);
        if(!spaces && !comments) break;
    }

}
//-----------------------------------------------------
bool skip_whitespaces(str_context* context){
    assert(context);

    bool is_there_space = false;
    while(context->str[context->pos] == ' '){
        context->pos++;
        is_there_space = true;
    }
    return is_there_space;
}
//-----------------------------------------------------
bool skip_comments(str_context* context){
    assert(context);

    int start_pos = context->pos;
    bool is_there_comment = false;
    if(is_next_word_like_this(context, start_comment_word)){
        int symb_in_comm = 0;
        is_there_comment = true;
        while(!is_next_word_like_this(context, end_comment_word) && context->str[context->pos] != '\n'){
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