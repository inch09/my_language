#ifndef DSL_H
#define DSL_H
//----------------------------------------------------------------- 
#define _FUNC(func) create_func_node(FUNC, func, NULL, NULL, NULL)
#define _OP(oper) create_op_node(OP, oper, NULL, NULL, NULL)
// #define _ADD()    create_node(FUNC, add_union, NULL, NULL, NULL)
// #define _SUB()    create_node(FUNC, sub_union, NULL, NULL, NULL)
// #define _MUL()    create_node(FUNC, mul_union, NULL, NULL, NULL)
// #define _DIV()    create_node(FUNC, div_union, NULL, NULL, NULL)
#define _POW()    create_node(FUNC, pow_union, NULL, NULL, NULL)
#define _LOG()    create_node(FUNC, log_union, NULL, NULL, NULL)
#define _SIN()    create_node(FUNC, sin_union, NULL, NULL, NULL)
#define _COS()    create_node(FUNC, cos_union, NULL, NULL, NULL)
#define _TG()     create_node(FUNC, tg_union, NULL, NULL, NULL)
#define _CTG()    create_node(FUNC, ctg_union, NULL, NULL, NULL)
#define _ARCSIN() create_node(FUNC, arcsin_union, NULL, NULL, NULL)
#define _ARCCOS() create_node(FUNC, arccos_union, NULL, NULL, NULL)
#define _ARCTG()  create_node(FUNC, arctg_union, NULL, NULL, NULL)
#define _ARCCTG() create_node(FUNC, arcctg_union, NULL, NULL, NULL)
//-----------------------------------------------------------------
#define _VAR(var_name) create_var_node(VAR, var_name, NULL, NULL, NULL)
#define _VARX()        create_node(VAR, var_x, NULL, NULL, NULL)
#define _VARY()        create_node(VAR, var_y, NULL, NULL, NULL)
//-----------------------------------------------------------------
#define _NUM(val) create_num_node(NUM, val, NULL, NULL, NULL)
//-----------------------------------------------------------------
#define _COPYL(node)    subtree_copy(node->left)
#define _COPYR(node)    subtree_copy(node->right)
//--------------------------------------------------
#endif