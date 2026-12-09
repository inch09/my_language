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
//-----------------------------------------------------
const char* arr_func[] = {"+", "-", "*", "/", "pow", "log", "sin", "cos", "tg", "ctg", "arcsin", "arccos", "arctg", "arcctg"};
const char* arr_unary_func[] = {"sin", "cos", "tg", "ctg", "arcsin", "arccos", "arctg", "arcctg"};
const char* arr_binary_func[] = {"+", "-", "*", "/", "pow", "log"};
//-----------------------------------------------------
node_t** lexical_analyzis(str_context* context, variable_arr* arr_of_var);
bool is_num(str_context* context);
node_t* get_num(str_context* context);
bool is_func(str_context* context);
node_t* get_func(str_context* context);
bool is_oper(str_context* context);
node_t* get_oper(str_context* context);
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
    return 0;
}
//-----------------------------------------------------
node_t** lexical_analyzis(str_context* context, variable_arr* arr_of_var){
    assert(context);
    assert(arr_of_var);



    while(context->str[context->pos] != '\0'){
        skip_non_signif_symb(context);
        char our_symb = context->str[context->pos];
        if(is_num(context)){
            node_t* node = get_num(context);
            //добавить в массив узлов
        } 
        else if(is_func(context)){
            node_t* node = get_func(context);
        }
        else if(is_oper(context)){
            node_t* node = get_oper(context);
        }
        else if(is_var(context, arr_of_var)){
            node_t* node = get_var(context, arr_of_var);
        }
        else{
            syntax_err();
            return NULL;
        }


    }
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

    if(is_next_word_like_this(context, open_bracket)) return true;
    if(is_next_word_like_this(context, close_bracket)) return true;
    if(is_next_word_like_this(context, IF_word)) return true;
    if(is_next_word_like_this(context, ASSIGNMENT_word)) return true;
    if(is_next_word_like_this(context, SEPARATOR_word)) return true;

    return false;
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
node_t* get_oper(str_context* context){
    assert(context);
    int start_pos = context->pos;

    if(is_next_word_like_this(context, open_bracket)) return _OP(OPBR);
    if(is_next_word_like_this(context, close_bracket)) return _OP(CLBR);
    if(is_next_word_like_this(context, IF_word)) return _OP(IF);
    if(is_next_word_like_this(context, ASSIGNMENT_word)) return _OP(ASSIGN);
    if(is_next_word_like_this(context, SEPARATOR_word)) return _OP(SEPAR);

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
                syntax_err();
            }
        }
    }
    return is_there_comment;
}