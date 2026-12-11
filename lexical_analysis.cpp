#include <stdio.h>
#include <assert.h>
#include <sys/stat.h>

#include "defines.h"
#include "dsl.h"
//#include "parser.h"
#include "tree_base_func.h"

//-----------------------------------------------------------
struct str_context{
    const char* str;
    int pos;
};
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
const char* ADD_word = "+";
const char* SUB_word = "-";
const char* MUL_word = "*";
const char* DIV_word = "/";
const char* open_brace = "{";  //фигурная скобка
const char* close_brace = "}";
const char* WHILE_word = "while"; //фигурная скобка
//-----------------------------------------------------
const char* arr_func[] = {"pow", "log", "sin", "cos", "tg", "ctg", "arcsin", "arccos", "arctg", "arcctg"};
// const char* arr_unary_func[] = {"sin", "cos", "tg", "ctg", "arcsin", "arccos", "arctg", "arcctg"};
// const char* arr_binary_func[] = {"+", "-", "*", "/", "pow", "log"};
//-----------------------------------------------------
arr_of_tokens lexical_analyzis(str_context* context);
bool is_num(str_context* context);
node_t* get_number(str_context* context);
bool is_func(str_context* context);
node_t* get_function(str_context* context);
bool is_oper(str_context* context);
node_t* get_oper(str_context* context);
bool is_var(str_context* context);
node_t* get_variable(str_context* context);
//-----------------------------------------------------
void skip_non_signif_symb(str_context* context);
bool skip_whitespaces_and_newlines(str_context* context);
bool skip_comments(str_context* context);
//-----------------------------------------------------
void skip_non_signif_symb(str_context* context);
bool skip_whitespaces_and_newlines(str_context* context);
bool skip_comments(str_context* context);
//-----------------------------------------------------
char* create_str_buffer(const char* file_name);
size_t get_file_size(const char* file_name);
//-----------------------------------------------------
bool is_alpha(char c);
bool is_digit(char c);
//-----------------------------------------------------
bool is_next_word_like_this(str_context* context, const char* word_of_interest);
int syntax_err(str_context* context);
//-----------------------------------------------------
// int main(){
//     FILE* viz_file = fopen("tree.txt", "w");
//     assert(viz_file); 

//     //char str[1000] = "int;1+(pow(1)(sin(3+1))-1)/2;";
//     char* str = create_str_buffer("my_lang_prog.txt");


//     str_context context = {};
//     context.str = str;

//     arr_of_tokens tokens = lexical_analyzis(&context, &arr_of_var);
//     tree_viz(tokens.arr[0], viz_file, &arr_of_var);

//     delete_tree(tokens.arr[0]);
//     fclose(viz_file);

//     return 0;
// }
//-----------------------------------------------------
arr_of_tokens lexical_analyzis(str_context* context){
    assert(context);

    const size_t start_len_tokens_arr = 10;
    const size_t scale_coeff = 2;
    size_t size_of_tokens_arr = start_len_tokens_arr;
    
    arr_of_tokens tokens = {.arr = NULL, .count_tokens = 0};
    node_t** arr_ptr = (node_t**) calloc(start_len_tokens_arr, sizeof(node_t*)); 
    assert(arr_ptr);
    tokens.arr = arr_ptr;

    tokens.count_tokens = 0;

    while(context->str[context->pos] != '\0'){
        node_t* node = NULL; 
        skip_non_signif_symb(context);
        if(context->str[context->pos] == '\0') break;

        if(is_num(context)){
            node = get_number(context);
        } 
        else if(is_oper(context)){
            node = get_oper(context);
        }
        else if(is_func(context)){
            node = get_function(context);
        }
        else if(is_var(context)){
            node = get_variable(context);
        }
        else{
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
//-----------------------------------------------------
bool is_num(str_context* context){
    assert(context);
    char our_symb = context->str[context->pos];
    return (our_symb >= '0' && our_symb <= '9');
}
//-----------------------------------------------------
node_t* get_number(str_context* context){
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
bool is_func(str_context* context){
    assert(context);
    int start_pos = context->pos;
    if(!is_alpha(context->str[start_pos])) return false;
    while(context->str[context->pos] != '\0'){
        if(!is_alpha(context->str[context->pos]) && !is_digit(context->str[context->pos])) break;
        context->pos++;
    }

    skip_non_signif_symb(context);
    if(!is_next_word_like_this(context, open_bracket)){
        context->pos = start_pos;
        return false;
    }

    context->pos = start_pos;
    //нужно добавить оператор инициализатор переменной
    return true;
}
//-----------------------------------------------------
node_t* get_function(str_context* context){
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

    return _FUNC(func_name);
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
    if(is_next_word_like_this(context, ADD_word)) is_oper = true;
    if(is_next_word_like_this(context, SUB_word)) is_oper = true;
    if(is_next_word_like_this(context, MUL_word)) is_oper = true;
    if(is_next_word_like_this(context, DIV_word)) is_oper = true;
    if(is_next_word_like_this(context, open_brace)) is_oper = true;
    if(is_next_word_like_this(context, close_brace)) is_oper = true;
    if(is_next_word_like_this(context, WHILE_word)) is_oper = true;

    context->pos = start_pos;
    printf("is oper = %d\n", is_oper);
    return is_oper;
}
//-----------------------------------------------------
node_t* get_oper(str_context* context){
    assert(context);
    // int start_pos = context->pos;

    if(is_next_word_like_this(context, open_bracket)) return _OP(OPBRACKET);
    if(is_next_word_like_this(context, close_bracket)) return _OP(CLBRACKET);
    if(is_next_word_like_this(context, IF_word)) return _OP(IF);
    if(is_next_word_like_this(context, ASSIGNMENT_word)) return _OP(ASSIGN);
    if(is_next_word_like_this(context, SEPARATOR_word)) return _OP(SEPAR);
    if(is_next_word_like_this(context, DECLARATION_word)) return _OP(DECLARATION);
    if(is_next_word_like_this(context, ADD_word)) return _OP(ADD);
    if(is_next_word_like_this(context, SUB_word)) return _OP(SUB);
    if(is_next_word_like_this(context, MUL_word)) return _OP(MUL);
    if(is_next_word_like_this(context, DIV_word)) return _OP(DIV);
    if(is_next_word_like_this(context, open_brace)) return _OP(OPBRACE);
    if(is_next_word_like_this(context, close_brace)) return _OP(CLBRACE);
    if(is_next_word_like_this(context, WHILE_word)) return _OP(WHILE);

    return NULL;
}
//-----------------------------------------------------
bool is_var(str_context* context){
    assert(context);
    int start_pos = context->pos;
    if(!is_alpha(context->str[start_pos])) return false;
    while(context->str[context->pos] != '\0'){
        if(!is_alpha(context->str[context->pos]) && !is_digit(context->str[context->pos])) break;
        context->pos++;
    }

    skip_non_signif_symb(context);
    if(is_next_word_like_this(context, open_bracket)){
        context->pos = start_pos;
        return false;
    }

    context->pos = start_pos;
    //нужно добавить оператор инициализатор переменной
    return true;
}

//-----------------------------------------------------
node_t* get_variable(str_context* context){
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

    return _VAR(var_name);
}

//-----------------------------------------------------
void skip_non_signif_symb(str_context* context){
    assert(context);

    while(true){
        bool spaces_and_newlines = skip_whitespaces_and_newlines(context);
        bool comments = skip_comments(context);
        if(!spaces_and_newlines && !comments) break;
    }

}
//-----------------------------------------------------
bool skip_whitespaces_and_newlines(str_context* context){
    assert(context);

    bool is_there_space_or_newline = false;
    while(context->str[context->pos] == ' ' || context->str[context->pos] == '\n'){
        context->pos++;
        is_there_space_or_newline = true;
    }
    return is_there_space_or_newline;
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
bool is_next_word_like_this(str_context* context, const char* word_of_interest){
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
int syntax_err(str_context* context){
    printf("<%s>, %d\n", context->str, context->pos);
    for(int i = 0; i < context->pos; i++){
        printf(" ");
    }
    printf("^\n");
    assert(strcmp("syntax error in string", "0") == 0);
    return 0;
}