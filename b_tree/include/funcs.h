#ifndef B_TREE_SRC_B_TREE_FUNCS_FUNCS_H
#define B_TREE_SRC_B_TREE_FUNCS_FUNCS_H

#include "structs.h"
#include "verification.h"

enum BTreeError b_tree_ctor(b_tree_t* tree, size_t t);
enum BTreeError b_tree_dtor(b_tree_t* tree);
enum BTreeError b_tree_insert(b_tree_t* tree, b_tree_elem_t key);
enum BTreeError b_tree_delete(b_tree_t* tree, b_tree_elem_t key);


#endif /*B_TREE_SRC_B_TREE_FUNCS_FUNCS_H*/
