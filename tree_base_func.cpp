#include <stdio.h>
#include "defines.h"
#include "tree_base_func.h"
#include <assert.h>
#include <malloc.h>
#include <string.h>


node_t* create_node(type_of_node type, node_value val, node_t* left, node_t* right, node_t* parent){

    node_t* new_node = (node_t*) calloc(1, sizeof(node_t));
    assert(new_node);

    new_node->type = type;    
    switch(type){
        case FUNC:
            (new_node->val).func_name = val.func_name;
            break;
        case OP:
            (new_node->val).oper_type = val.oper_type;
            break;
        case VAR:
            (new_node->val).var_name = val.var_name;
            break;
        case NUM:
            (new_node->val).num = val.num;
            break;
        default:
            break;
    }
    new_node->left = left;
    new_node->right = right;
    new_node->parent = parent;

    return new_node;
}
//-----------------------------------------------------------------
node_t* create_num_node(type_of_node type, double num, node_t* left, node_t* right, node_t* parent){
    assert(type == NUM);

    node_value union_num = {.num = num};
    node_t* new_node = create_node(NUM, union_num, left, right, parent);
    return new_node;
}
//-----------------------------------------------------------------
node_t* create_var_node(type_of_node type, char* var, node_t* left, node_t* right, node_t* parent){
    assert(type == VAR);
    assert(var);

    node_value union_var = {.var_name = var};
    node_t* new_node = create_node(VAR, union_var, left, right, parent);
    return new_node;
}
//-----------------------------------------------------------------
node_t* create_func_node(type_of_node type, char* func, node_t* left, node_t* right, node_t* parent){
    assert(type == FUNC);
    assert(func);

    node_value union_func = {.func_name = func};
    node_t* new_node = create_node(FUNC, union_func, left, right, parent);
    return new_node;
}
//-----------------------------------------------------------------
node_t* create_op_node(type_of_node type, type_of_operation oper, node_t* left, node_t* right, node_t* parent){
    assert(type == OP);

    node_value union_oper = {.oper_type = oper};
    node_t* new_node = create_node(OP, union_oper, left, right, parent);
    return new_node;
}
//-----------------------------------------------------------------
void delete_node(node_t* node){
    assert(node);
    free(node);
    return;
}
//-----------------------------------------------------------------
void delete_tree(node_t* node){
    assert(node);

    if (is_node_have_left(node)) delete_tree(node->left);
    if(is_node_have_right(node)) delete_tree(node->right);

    delete_node(node);
}
//----------------------------------------------------------------------------
void link_nodes(node_t* parent, node_t* left, node_t* right){
    assert(parent);
    
    if(left != NULL){
        set_node_left   (parent, left);
        set_node_parent (left, parent);
    }
    if(right != NULL){
        set_node_right  (parent, right);
        set_node_parent (right, parent);
    }
}    
//-----------------------------------------------------------------
void set_node_left(node_t* node, node_t* left){
    //assert(node);
    node->left = left;
    return;
}
//-----------------------------------------------------------------
void set_node_right(node_t* node, node_t* right){
    //assert(node);
    node->right = right;
    return;
}
//-----------------------------------------------------------------
void set_node_parent(node_t* node, node_t* parent){
    //assert(node);
    node->parent = parent;
    return;
}
//-----------------------------------------------------------------
bool is_node_have_left(node_t* node){
    assert(node);
    return (node->left != NULL);
}
//-----------------------------------------------------------------
bool is_node_have_right(node_t* node){
    assert(node);
    return (node->right != NULL);
}
//-----------------------------------------------------------------
bool is_node_have_parent(node_t* node){
    assert(node);
    return (node->parent != NULL);
}
//-----------------------------------------------------------------
void tree_viz(node_t* root, FILE* viz_file){
    assert(root);
    assert(viz_file);

    fprintf(viz_file, "digraph{\n");
    create_node_viz(root, viz_file);
    create_edge_viz(root, viz_file);
    fprintf(viz_file, "}");
}
//----------------------------------------------------------------------------
void create_node_viz(node_t* node, FILE* viz_file){
    assert(node);
    assert(viz_file);

    switch(node->type){
        case FUNC:
            create_func_node_viz(node, viz_file);
            break;
        case OP:
            create_op_node_viz(node, viz_file);
            break;
        case VAR:
            create_var_node_viz(node, viz_file/*, arr*/);
            break;
        case NUM:
            create_num_node_viz(node, viz_file);
            break;
        default:
            printf("Error type node\n");
            break;
    }

    if(is_node_have_left(node))  create_node_viz(node->left,  viz_file); 
    if(is_node_have_right(node)) create_node_viz(node->right, viz_file);
    
    if(is_node_have_left(node) && is_node_have_right(node)){
        fprintf(viz_file, "{rank = same; node%p; node%p};\n", (void*) node->left, (void*) node->right);
    }
}
//----------------------------------------------------------------------------
void create_func_node_viz(node_t* node, FILE* viz_file){
    assert(node);
    assert(viz_file);
    assert(node->type == FUNC);

    // const size_t max_size_of_func_name = 100;
    // char func_name[max_size_of_func_name] = "";

    // switch ((node->val).func_type)
    // {
    // case POW:   
    //     strcpy(func_name, "^");
    //     break;
    // case LOG:
    //     strcpy(func_name, "log");
    //     break;
    // case SIN:
    //     strcpy(func_name, "sin");
    //     break;
    // case COS:
    //     strcpy(func_name, "cos");
    //     break;
    // case TG:
    //     strcpy(func_name, "tg");
    //     break;  
    // case CTG:
    //     strcpy(func_name, "ctg");
    //     break;        
    // case ARCSIN:
    //     strcpy(func_name, "arcsin");
    //     break;
    // case ARCCOS:
    //     strcpy(func_name, "arccos");
    //     break;
    // case ARCTG:
    //     strcpy(func_name, "arctg");
    //     break;  
    // case ARCCTG:
    //     strcpy(func_name, "arcctg");
    //     break;                
    // default:
    //     printf("Invalid type of function\n");
    //     break;
    // }
    fprintf(viz_file, "node%p[shape = circle, label = \"%s\", style = \"filled\", fillcolor = \"#91df72\"];\n", (void*) node, node->val.func_name);
}
//----------------------------------------------------------------------------
void create_op_node_viz(node_t* node, FILE* viz_file){
    assert(node);
    assert(viz_file);
    assert(node->type == OP);

    const size_t max_size_of_oper_name = 100;
    char oper_name[max_size_of_oper_name] = "";

    switch ((node->val).oper_type)
    {
    case CONNECT_NODE:
        strcpy(oper_name, "C");
        fprintf(viz_file, "node%p[shape = circle, label = \"%s\", style = \"filled\", fillcolor = \"#e48484\"];\n", (void*) node, oper_name);
        return;
    case ASSIGN:
        strcpy(oper_name, "=");
        break;  
    case IF:
        strcpy(oper_name, "if");
        break;
    case OPBRACKET:
        strcpy(oper_name, "(");
        break;
    case CLBRACKET:
        strcpy(oper_name, ")");
        break;
    case SEPAR:
        strcpy(oper_name, ";");
        break;
    case DECLARATION:
        strcpy(oper_name, "int");
        break;
    case CALL:
        strcpy(oper_name, "call");
        break;       
    case RETURN:
        strcpy(oper_name, "return");
        break;       
    case ADD:
        strcpy(oper_name, "+");
        break;  
    case SUB:
        strcpy(oper_name, "-");
        break;
    case MUL:
        strcpy(oper_name, "*");
        break;
    case DIV:
        strcpy(oper_name, "/");
        break;
    case OPBRACE:
        strcpy(oper_name, "{");
        break;
    case CLBRACE:
        strcpy(oper_name, "}");
        break;
    case WHILE:
        strcpy(oper_name, "while");
        break;
    case BREAK:
        strcpy(oper_name, "break");
        break;
    case CONTINUE:
        strcpy(oper_name, "continue");
        break;
    case START:
        strcpy(oper_name, "START");
        fprintf(viz_file, "node%p[shape = circle, label = \"%s\", style = \"filled\", fillcolor = \"#dc4fe6\"];\n", (void*) node, oper_name);
        return;
    case END:
        strcpy(oper_name, "END");
        fprintf(viz_file, "node%p[shape = circle, label = \"%s\", style = \"filled\", fillcolor = \"#dc4fe6\"];\n", (void*) node, oper_name);
        return;
    case PRINT:
        strcpy(oper_name, "print");
        break;
    case SCAN:
        strcpy(oper_name, "scan");
        break;
    case GREATER:
        strcpy(oper_name, ">");
        break;
    case LESS:
        strcpy(oper_name, "<");
        break;
    case EQUAL:
        strcpy(oper_name, "==");
        break;
    default:
        printf("Invalid type of operatiom\n");
        break;
    }
    fprintf(viz_file, "node%p[shape = triangle, label = \"%s\", style = \"filled\", fillcolor = \"#8cd1e4\"];\n", (void*) node, oper_name);
    // изменить цвет
}
//----------------------------------------------------------------------------
void create_var_node_viz(node_t* node, FILE* viz_file/*, variable_arr* arr*/){
    assert(node);
    assert(viz_file);
    assert(node->type == VAR);

    // const size_t max_size_of_var_name = 10;
    // char var_name[max_size_of_var_name] = "";

    // for(size_t i = 0; i < arr->num_of_vars; i++){
    //     if(i == (size_t)(node->val).var){
    //         printf("%zu, <%s>\n", i, arr->arr[i].name);
    //         strcpy(var_name, (arr->arr[i]).name);
    //         break;
    //     }
    // }

    fprintf(viz_file, "node%p[shape = square, label = \"%s\", style = \"filled\", fillcolor = \"#fff0b6\"];\n", (void*) node, node->val.var_name);
}
//----------------------------------------------------------------------------
void create_num_node_viz(node_t* node, FILE* viz_file){
    assert(node);
    assert(viz_file);
    assert(node->type == NUM);

    fprintf(viz_file, "node%p[shape = Mrecord, label = \"%lg\", style = \"filled\", fillcolor = \"#f79eef\"];\n", (void*) node, (node->val).num);
}
//----------------------------------------------------------------------------
void create_edge_viz(node_t* node, FILE* viz_file){
    assert(node);
    assert(viz_file);

    if(is_node_have_left(node)){ 
        fprintf(viz_file, "node%p->node%p;\n", (void*) node, (void*) node->left);
        create_edge_viz(node->left, viz_file);
    }
    if(is_node_have_right(node)){ 
        fprintf(viz_file, "node%p->node%p;\n", (void*) node, (void*) node->right);
        create_edge_viz(node->right, viz_file);
    }      
}
//----------------------------------------------------------------------------
node_t* subtree_copy(node_t* node){
    assert(node);

    node_t* left_child = NULL;
    node_t* right_child = NULL;
    if(is_node_have_left(node))  left_child  = subtree_copy(node->left);
    if(is_node_have_right(node)) right_child = subtree_copy(node->right);

    node_t* copy_node = node_copy(node);
    if(left_child != NULL || right_child != NULL) link_nodes(copy_node, left_child, right_child);

    return copy_node;
}
//----------------------------------------------------------------------------
node_t* node_copy(node_t* node){
    assert(node);

    node_t* copy_node = (node_t*) calloc(1, sizeof(node_t));
    assert(copy_node);

    copy_node->type = node->type;
    switch(node->type){
        case FUNC:
            (copy_node->val).func_name = (node->val).func_name;
            break;
        case OP:
            (copy_node->val).oper_type = (node->val).oper_type;
            break;
        case VAR:
            (copy_node->val).var_name = (node->val).var_name;
            break;
        case NUM:
            (copy_node->val).num = (node->val).num;
            break;
        default:
            break;
    }
    copy_node->val = node->val;
    copy_node->left = node->left;
    copy_node->right = node->right;
    copy_node->parent = node->parent;

    return copy_node;
}
//----------------------------------------------------------------------------
node_t* node_copy_without_new_node(node_t* node_copy_to, node_t* node_copy_from){
    assert(node_copy_to);
    assert(node_copy_from);

    node_copy_to->type   = node_copy_from->type;
    switch(node_copy_from->type){
        case FUNC:
            (node_copy_to->val).func_name = (node_copy_from->val).func_name;
            break;
        case OP:
            (node_copy_to->val).oper_type = (node_copy_from->val).oper_type;
            break;
        case VAR:
            (node_copy_to->val).var_name = (node_copy_from->val).var_name;
            break;
        case NUM:
            (node_copy_to->val).num = (node_copy_from->val).num;
            break;
        default:
            break;
    }
    node_copy_to->left   = node_copy_from->left;
    node_copy_to->right  = node_copy_from->right;
    node_copy_to->parent = node_copy_from->parent;

    return node_copy_to;
}