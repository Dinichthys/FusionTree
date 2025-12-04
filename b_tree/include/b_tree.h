#ifndef B_TREE_B_TREE_H
#define B_TREE_B_TREE_H

#include <stdlib.h>
#include <malloc.h>
#include <assert.h>
#include <stdint.h>

typedef uint64_t b_tree_elem_t;

struct node_t {
    node_t** children;
    size_t children_num;

    b_tree_elem_t* keys;
    size_t keys_num;

    node_t* parent;
};

struct b_tree_t {
    node_t* root;
    size_t rank;
};

node_t* BTreeNodeConstruct(size_t children_num);
void BTreeNodeDestruct(node_t* node);

#endif // B_TREE_B_TREE_H
