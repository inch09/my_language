#include <assert.h>

#include "defines.h"
#include "dsl.h"
#include "tree_base_func.h"
#include "parser.h"

int main(){

    FILE* viz_file = fopen("tree.txt", "w");
    assert(viz_file); 

    char str[1000] = "hui=1+(pow(y)(sin(x+1))-1)/2$";

    variable_arr arr_of_var = {};
    str_context context = {};
    context.str = str;

    node_t* node = get_G(&context, &arr_of_var);
    tree_viz(node, viz_file, &arr_of_var);

    delete_tree(node);
    fclose(viz_file);

    return 0;
}