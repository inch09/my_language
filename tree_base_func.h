#ifndef GENERAL_FUNC_TREE_H
#define GENERAL_FUNC_TREE_H

#include "defines.h"
#include <stdio.h>
//-----------------------------------------------------------------
node_t* create_node(type_of_node type, node_value val, node_t* left, node_t* right, node_t* parent);
node_t* create_num_node(type_of_node type, double num, node_t* left, node_t* right, node_t* parent);
node_t* create_var_node(type_of_node type, char* var, node_t* left, node_t* right, node_t* parent);
node_t* create_func_node(type_of_node type, type_of_function func, node_t* left, node_t* right, node_t* parent);
node_t* create_op_node(type_of_node type, type_of_operation oper, node_t* left, node_t* right, node_t* parent);
void delete_node(node_t* node);
void delete_tree(node_t* node);
//-----------------------------------------------------------------
void link_nodes(node_t* parent, node_t* left, node_t* right);
void set_node_left(node_t* node, node_t* left);
void set_node_right(node_t* node, node_t* right);
void set_node_parent(node_t* node, node_t* parent);
bool is_node_have_left(node_t* node);
bool is_node_have_right(node_t* node);
bool is_node_have_parent(node_t* node);
//-----------------------------------------------------------------
void tree_viz(node_t* root, FILE* viz_file, variable_arr* arr);
void create_node_viz(node_t* node, FILE* viz_file, variable_arr* arr);
void create_edge_viz(node_t* node, FILE* viz_file);
void create_func_node_viz(node_t* node, FILE* viz_file);
void create_op_node_viz(node_t* node, FILE* viz_file);
void create_var_node_viz(node_t* node, FILE* viz_file/*, variable_arr* arr*/);
void create_num_node_viz(node_t* node, FILE* viz_file);
//-----------------------------------------------------------------
node_t* subtree_copy(node_t* node);
node_t* node_copy(node_t* node);
node_t* node_copy_without_new_node(node_t* node_copy_to, node_t* node_copy_from);

#endif