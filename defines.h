#ifndef DEFINES_H
#define DEFINES_H

#include <stddef.h>

//-----------------------------------------------------------------
enum type_of_node{
    FUNC = 0,
    OP   = 1,
    VAR  = 2,
    NUM  = 3
};
//-----------------------------------------------------------------
enum type_of_function{
    POW = 0,
    LOG = 1,
    SIN = 2,
    COS = 3,
    TG = 4,
    CTG = 5,
    ARCSIN = 6,
    ARCCOS = 7,
    ARCTG = 8,
    ARCCTG = 9
};
//-----------------------------------------------------------------
enum type_of_operation{
    CONNECT_NODE = 0,
    ASSIGN = 1,
    IF = 2,
    OPBRACKET = 4, //открыв скобочка
    CLBRACKET = 5, //закр скобочка
    SEPAR = 6,
    DECLARATION = 7,
    CALL = 8,
    RETURN = 9,
    ADD = 10,
    SUB = 11,
    MUL = 12,
    DIV = 13,
    OPBRACE = 14, //открыв фигурная скобка
    CLBRACE = 15, //закрыв фигурная скобка
    WHILE = 16,
    BREAK = 17,
    CONTINUE = 18,
    START = 19,
    END = 20,
    PRINT = 21,
    SCAN = 22,
    GREATER = 23,
    LESS = 24,
    EQUAL = 25,
    SQRT = 26
};
//-----------------------------------------------------------------
struct variable{
    char* name;
    double value;
    size_t ind_in_ram;
};
//-----------------------------------------------------------------
struct function{
    char* name;
    char* param_name;
    int count_parameters;
    int count_local_vars;
    bool is_recursive;
};
//-----------------------------------------------------------------
struct variable_arr{
    variable* arr;
    size_t num_of_vars;
    size_t max_num_of_vars;
};
//-----------------------------------------------------------------
struct function_arr{
    function* arr;
    size_t num_of_functions;
    size_t max_num_of_functions;
};
//-----------------------------------------------------------------
enum type_of_variable{
    X = 0,
    Y = 1
};
//-----------------------------------------------------------------
union node_value{
    double num;
    char* func_name;
    type_of_operation oper_type;
    char* var_name;
};
//-----------------------------------------------------------------
struct node_t{
    type_of_node type;
    node_value val;
    node_t* left;
    node_t* right;
    node_t* parent;
};
//-----------------------------------------------------------------
// const node_value pow_union =    {.func_type = POW}; 
// const node_value log_union =    {.func_type = LOG}; 
// const node_value sin_union =    {.func_type = SIN}; 
// const node_value cos_union =    {.func_type = COS}; 
// const node_value tg_union =     {.func_type = TG}; 
// const node_value ctg_union =    {.func_type = CTG};
// const node_value arcsin_union = {.func_type = ARCSIN}; 
// const node_value arccos_union = {.func_type = ARCCOS}; 
// const node_value arctg_union =  {.func_type = ARCTG}; 
// const node_value arcctg_union = {.func_type = ARCCTG}; 
//-----------------------------------------------------------------
// const node_value var_x = {.var = X};
// const node_value var_y = {.var = Y};

#endif