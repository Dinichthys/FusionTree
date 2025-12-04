#include <stdlib.h>
#include <malloc.h>
#include <assert.h>

#include "../include/b_tree.h"

node_t* BTreeNodeConstruct(size_t rank) {
    node_t* node = (node_t*) calloc(1, sizeof(node_t));
    if (node == NULL) {
        return NULL;
    }

    node->children_num = 2 * rank;
    node->children = (node_t**) calloc(node->children_num, sizeof(node_t*));
    if (node->children == NULL) {
        free(node);
        return NULL;
    }
    node->keys = (b_tree_elem_t*) calloc(node->children_num, sizeof(b_tree_elem_t));
    if (node->keys == NULL) {
        free(node->children);
        free(node);
        return NULL;
    }

    node->keys_num = 0;

    node->parent = NULL;

    return node;
}

void BTreeNodeDestruct(node_t* node) {
    if (node == NULL) {
        return;
    }

    if (node->keys != NULL) {
        free(node->keys);
    }

    if (node->children != NULL) {
        for (size_t i = 0; i < node->keys_num + 1; i++) {
            BTreeNodeDestruct(node->children[i]);
        }
        free(node->children);
    }

    free(node);
}
