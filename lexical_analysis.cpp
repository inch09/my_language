#include <stdio.h>
#include <assert.h>
#include "defines.h"
#include "parser.h"
//-----------------------------------------------------
const char* start_comment_word = "//"; //потом что-нибудь с сектором газа придумать
const char* end_comment_word = "//";
//-----------------------------------------------------
void skip_non_signif_symb(str_context* context);
bool skip_whitespaces(str_context* context);
bool skip_comments(str_context* context);
//-----------------------------------------------------
int main(){
    return 0;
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
        while(!is_next_word_like_this(context, end_comment_word)){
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