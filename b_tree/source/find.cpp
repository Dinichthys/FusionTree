#include "../include/find.h"

#include <assert.h>

static bool BTreeFindInNode(const node_t* node, b_tree_elem_t val);

bool BTreeFind(const b_tree_t* t, b_tree_elem_t val) {
    assert(t != NULL);

    return BTreeFindInNode(t->root, val);
}

static bool BTreeFindInNode(const node_t* node, b_tree_elem_t val) {
    if (node == NULL) {
        return false;
    }

    size_t found_idx = 0;
    while ((found_idx < node->keys_num) && (val > node->keys[found_idx])) {
        found_idx++;
    }

    if (found_idx == node->keys_num) {
        return (node->children[found_idx] == NULL) ? false : BTreeFindInNode(node->children[found_idx], val);
    }

    return (node->keys[found_idx] == val)
                ? true
                : (node->children[found_idx] == NULL)
                    ? false
                    : BTreeFindInNode(node->children[found_idx], val);
}
