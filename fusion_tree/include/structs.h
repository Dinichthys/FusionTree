#ifndef FUSION_TREE_SRC_B_TREE_B_TREE_STRUCTS_H
#define FUSION_TREE_SRC_B_TREE_B_TREE_STRUCTS_H

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

typedef uint64_t fusion_tree_elem_t;

typedef struct FusionTreeNode {
    bool is_leaf;

    size_t keys_cnt;

    fusion_tree_elem_t mask;
    fusion_tree_elem_t sketch_container;

    fusion_tree_elem_t* keys;
    struct FusionTreeNode** children;
} fusion_tree_node_t;

typedef struct FusionTree {
    size_t t;

    fusion_tree_node_t* root;
} fusion_tree_t;

#endif /*FUSION_TREE_SRC_B_TREE_B_TREE_STRUCTS_H*/
