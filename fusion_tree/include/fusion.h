#ifndef FUSION_TREE_FUSION_H
#define FUSION_TREE_FUSION_H

#include <stdlib.h>
#include <malloc.h>
#include <assert.h>
#include <stdint.h>

typedef uint64_t fusion_tree_elem_t;

struct fusion_node_t {
    fusion_node_t** children;
    size_t children_num;

    fusion_tree_elem_t* keys;
    size_t keys_num;

    fusion_tree_elem_t mask;
    fusion_tree_elem_t sketch_container;


    fusion_node_t* parent;
};

struct fusion_tree_t {
    fusion_node_t* root;
    size_t rank = 2;
};

fusion_node_t* FusionTreeNodeConstruct(size_t children_num);
void FusionTreeNodeDestruct(fusion_node_t* node);
fusion_tree_elem_t FusionTreeSketch(fusion_node_t* node, fusion_tree_elem_t key);
void UpdateSketchContainer(fusion_node_t* node);
size_t FusionFindSubtreeIndex(fusion_node_t* node, fusion_tree_elem_t key);

#endif // FUSION_TREE_FUSION_H
