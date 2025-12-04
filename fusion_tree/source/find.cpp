#include "../include/find.h"

#include <assert.h>

static bool FusionTreeFindInNode(fusion_node_t* node, fusion_tree_elem_t val);

bool FusionTreeFind(const fusion_tree_t* t, fusion_tree_elem_t val) {
    assert(t != NULL);

    return FusionTreeFindInNode(t->root, val);
}

static bool FusionTreeFindInNode(fusion_node_t* node, fusion_tree_elem_t val) {
    if (node == NULL) {
        return false;
    }

    size_t found_idx = FusionFindSubtreeIndex(node, val);

    if (found_idx == node->keys_num) {
        return (node->children[found_idx] == NULL) ? false : FusionTreeFindInNode(node->children[found_idx], val);
    }

    return (node->keys[found_idx] == val)
                ? true
                : (node->children[found_idx] == NULL)
                    ? false
                    : FusionTreeFindInNode(node->children[found_idx], val);
}
