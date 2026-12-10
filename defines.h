#ifndef DEFINES_H
#define DEFINES_H

//-----------------------------------------------------------------
enum type_of_node{
    FUNC = 0,
    OP   = 1,
    VAR  = 2,
    NUM  = 3
};
//-----------------------------------------------------------------
enum type_of_function{
    ADD = 0,
    SUB = 1,
    MUL = 2,
    DIV = 3,
    POW = 4,
    LOG = 5,
    SIN = 6,
    COS = 7,
    TG = 8,
    CTG = 9,
    ARCSIN = 10,
    ARCCOS = 11,
    ARCTG = 12,
    ARCCTG = 13
};
//-----------------------------------------------------------------
enum type_of_operation{
    ASSIGN = 0,
    IF = 1,
    OPBR = 2, //открыв скобочка
    CLBR = 3, //закр скобочка
    SEPAR = 4,
    DECLARATION = 5
};
//-----------------------------------------------------------------
struct variable{
    char* name;
    double value;
};
//-----------------------------------------------------------------
struct variable_arr{
    variable* arr;
    size_t num_of_vars;
};
//-----------------------------------------------------------------
enum type_of_variable{
    X = 0,
    Y = 1
};
//-----------------------------------------------------------------
union node_value{
    double num;
    type_of_function func_type;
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
const node_value add_union =    {.func_type = ADD};
const node_value sub_union =    {.func_type = SUB}; 
const node_value mul_union =    {.func_type = MUL}; 
const node_value div_union =    {.func_type = DIV}; 
const node_value pow_union =    {.func_type = POW}; 
const node_value log_union =    {.func_type = LOG}; 
const node_value sin_union =    {.func_type = SIN}; 
const node_value cos_union =    {.func_type = COS}; 
const node_value tg_union =     {.func_type = TG}; 
const node_value ctg_union =    {.func_type = CTG};
const node_value arcsin_union = {.func_type = ARCSIN}; 
const node_value arccos_union = {.func_type = ARCCOS}; 
const node_value arctg_union =  {.func_type = ARCTG}; 
const node_value arcctg_union = {.func_type = ARCCTG}; 
//-----------------------------------------------------------------
// const node_value var_x = {.var = X};
// const node_value var_y = {.var = Y};

#endif