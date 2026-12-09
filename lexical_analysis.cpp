#include <stdio.h>
#include <assert.h>
#include "defines.h"
#include "dsl.h"
#include "parser.h"
#include "tree_base_func.h"
//-----------------------------------------------------
const char* start_comment_word = "//"; //потом что-нибудь с сектором газа придумать
const char* end_comment_word = "//";
const char* arr_func[] = {"+", "-", "*", "/", "pow", "log", "sin", "cos", "tg", "ctg", "arcsin", "arccos", "arctg", "arcctg"};
const char* arr_unary_func[] = {"sin", "cos", "tg", "ctg", "arcsin", "arccos", "arctg", "arcctg"};
const char* arr_binary_func[] = {"+", "-", "*", "/", "pow", "log"};
//-----------------------------------------------------
void skip_non_signif_symb(str_context* context);
bool skip_whitespaces(str_context* context);
bool skip_comments(str_context* context);
//-----------------------------------------------------
int main(){
    return 0;
}
//-----------------------------------------------------
void lexical_analyzis(str_context* context, variable_arr* arr_of_var){
    assert(context);
    assert(arr_of_var);

    while(context->str[context->pos] != '\0'){
        skip_non_signif_symb(context);
        char our_symb = context->str[context->pos];
        if(is_num(context)){
            node_t* node = get_num(context);
            //добавить в массив узлов
        } 
        else if(our_symb == '('){
            node_t* node = _OP(OPBR);
        }  
        else if(our_symb == ')'){
            node_t* node = _OP(CLBR);
        }
        else if(is_func(context)){
            node_t* node = get_func(context);
        }        ;
        else if(is_oper(context))        ;
        else if(is_var(context))         ;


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