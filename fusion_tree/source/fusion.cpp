#include <stdlib.h>
#include <malloc.h>
#include <assert.h>

#include "../include/fusion.h"

fusion_node_t* FusionTreeNodeConstruct(size_t rank) {
    fusion_node_t* node = (fusion_node_t*) calloc(1, sizeof(fusion_node_t));
    if (node == NULL) {
        return NULL;
    }

    node->children_num = 2 * rank;
    node->children = (fusion_node_t**) calloc(node->children_num, sizeof(fusion_node_t*));
    if (node->children == NULL) {
        free(node);
        return NULL;
    }
    node->keys = (fusion_tree_elem_t*) calloc(node->children_num, sizeof(fusion_tree_elem_t));
    if (node->keys == NULL) {
        free(node->children);
        free(node);
        return NULL;
    }

    node->keys_num = 0;

    node->parent = NULL;

    return node;
}

void FusionTreeNodeDestruct(fusion_node_t* node) {
    if (node == NULL) {
        return;
    }

    if (node->keys != NULL) {
        free(node->keys);
    }

    if (node->children != NULL) {
        for (size_t i = 0; i < node->keys_num + 1; i++) {
            FusionTreeNodeDestruct(node->children[i]);
        }
        free(node->children);
    }

    free(node);
}

static void FusionSetSignificantBits(fusion_node_t* node) {
    fusion_tree_elem_t diff = 0;
    for (size_t i = 0; i < node->keys_num - 1; i++) {
        for (size_t j = i + 1; j < node->keys_num; j++) {
            diff |= node->keys[i] ^ node->keys[j];
        }
    }

    node->mask = diff & ~(diff >> 1);
}

fusion_tree_elem_t FusionTreeSketch(fusion_node_t* node, fusion_tree_elem_t key) {
    fusion_tree_elem_t result = 0;
    size_t bit_pos = 0;
    for (size_t i = 0; i < sizeof(fusion_tree_elem_t) * 8; i++) {
        if (node->mask & (1UL << i)) {
            if (key & (1UL << i)) {
                result |= (1UL << bit_pos);
            }
            bit_pos++;
        }
    }
    return result;
}

void UpdateSketchContainer(fusion_node_t* node) {
    if (node == NULL) {
        return;
    }

    UpdateSketchContainer(node->children[0]);
    UpdateSketchContainer(node->children[1]);
    UpdateSketchContainer(node->children[2]);
    UpdateSketchContainer(node->children[3]);
    FusionSetSignificantBits(node);
    fusion_tree_elem_t res = 0;
    if (node->keys_num > 0) {
        res += FusionTreeSketch(node, node->keys[0]) * 0x0100'0000;
        if (node->keys_num > 1) {
            res += FusionTreeSketch(node, node->keys[1]) * 0x0001'0000;
            if (node->keys_num > 2) {
                res += FusionTreeSketch(node, node->keys[2]) * 0x0000'0100;
            }
        }
    }

    node->sketch_container = res;
}

size_t FusionFindSubtreeIndex(fusion_node_t* node, fusion_tree_elem_t key) {
    fusion_tree_elem_t signing_bits =
        (FusionTreeSketch(node, key) * 0x0101'0101 + 0x8080'8080) - node->sketch_container;

    signing_bits = signing_bits & 0x8080'8080;
    return ((signing_bits >> 7) & 1)
         + ((signing_bits >> 15) & 1)
         + ((signing_bits >> 23) & 1)
         + (signing_bits >> 31)
         - (4 - node->keys_num);
}
