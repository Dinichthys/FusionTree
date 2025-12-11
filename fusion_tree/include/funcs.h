#ifndef FUSION_TREE_SRC_B_TREE_FUNCS_FUNCS_H
#define FUSION_TREE_SRC_B_TREE_FUNCS_FUNCS_H

#include "structs.h"
#include "verification.h"

enum FusionTreeError fusion_tree_ctor(fusion_tree_t* tree, size_t t);
enum FusionTreeError fusion_tree_dtor(fusion_tree_t* tree);
enum FusionTreeError fusion_tree_insert(fusion_tree_t* tree, fusion_tree_elem_t key);
enum FusionTreeError fusion_tree_delete(fusion_tree_t* tree, fusion_tree_elem_t key);


#endif /*FUSION_TREE_SRC_B_TREE_FUNCS_FUNCS_H*/
