#include "../include/insert.h"

#include "../include/verify.h"

static FusionTreeError FusionTreeNodeInsert(fusion_node_t** node_ptr, fusion_tree_elem_t val, size_t size, fusion_node_t* parent);
static FusionTreeError FusionTreeLeafInsert(fusion_node_t* node, fusion_tree_elem_t val);
static FusionTreeError FusionTreeInsertToParent(fusion_node_t* node, fusion_node_t* inserting_node, fusion_tree_elem_t val);

FusionTreeError FusionTreeInsert(fusion_tree_t* t, fusion_tree_elem_t val) {
    FusionTreeError error = FusionTreeVerify(t);
    if ((error != kDoneFusionTree) && (error != kNullPtrRootFusionTree)) {
        return error;
    }

    error = FusionTreeNodeInsert(&(t->root), val, t->rank, NULL);

    while(t->root->parent != NULL) {
        t->root = t->root->parent;
    }

    UpdateSketchContainer(t->root);
    return error;
}

static FusionTreeError FusionTreeNodeInsert(fusion_node_t** node_ptr, fusion_tree_elem_t val, size_t rank, fusion_node_t* parent) {
    assert(node_ptr != 0);

    if (*node_ptr == NULL) {
        *node_ptr = FusionTreeNodeConstruct(rank);
        (*node_ptr)->keys[0] = val;
        (*node_ptr)->keys_num++;
        (*node_ptr)->parent = parent;
        return kDoneFusionTree;
    }

    fusion_node_t* node = *node_ptr;

    if (node->children[0] == NULL) {
        return FusionTreeLeafInsert(node, val);
    }

    size_t idx = FusionFindSubtreeIndex(node, val);
    return FusionTreeNodeInsert(node->children + idx, val, rank, node);
}

static FusionTreeError FusionTreeLeafInsert(fusion_node_t* node, fusion_tree_elem_t val) {
    assert(node != 0);

    for (size_t i = FusionFindSubtreeIndex(node, val); i <= node->keys_num; i++) {
        if (node->keys[i] > val) {
            fusion_tree_elem_t tmp = node->keys[i];
            node->keys[i] = val;
            val = tmp;
        }
    }

    node->keys[node->keys_num] = val;
    if (node->keys_num < node->children_num - 1) {
        node->keys_num++;
        return kDoneFusionTree;
    }

    fusion_node_t* inserting_node = FusionTreeNodeConstruct(node->children_num / 2);
    for (size_t i = (node->children_num - 1) / 2 + 1; i < node->children_num; i++) {
        inserting_node->keys[i - ((node->children_num - 1) / 2 + 1)] = node->keys[i];
        inserting_node->keys_num++;
        node->keys_num--;
    }
    fusion_tree_elem_t new_insert_elem = node->keys[(node->children_num - 1) / 2];

    return FusionTreeInsertToParent(node, inserting_node, new_insert_elem);
}

static FusionTreeError FusionTreeInsertToParent(fusion_node_t* node, fusion_node_t* inserting_node, fusion_tree_elem_t val) {
    assert(node != NULL);
    assert(inserting_node != NULL);

    if (node->parent == NULL) {
        fusion_node_t* new_root = FusionTreeNodeConstruct(node->children_num / 2);
        new_root->keys[0] = val;
        new_root->children[0] = node;
        new_root->children[1] = inserting_node;
        new_root->keys_num++;
        node->parent = new_root;
        inserting_node->parent = new_root;
        return kDoneFusionTree;
    }

    fusion_node_t* parent = node->parent;
    for (size_t i = FusionFindSubtreeIndex(parent, val); i <= parent->keys_num; i++) {
        if (parent->keys[i] > val) {
            fusion_tree_elem_t tmp = parent->keys[i];
            parent->keys[i] = val;
            val = tmp;
            inserting_node->parent = parent;
            fusion_node_t* fusion_node_tmp = parent->children[i];
            parent->children[i] = inserting_node;
            inserting_node = fusion_node_tmp;
        }
    }

    parent->keys[parent->keys_num] = val;

    if (parent->keys_num < parent->children_num - 1) {
        parent->children[parent->keys_num + 1] = inserting_node;
        parent->keys_num++;
        inserting_node->parent = parent;
        return kDoneFusionTree;
    }

    fusion_node_t* new_inserting_node = FusionTreeNodeConstruct(parent->children_num / 2);
    for (size_t i = (parent->children_num - 1) / 2 + 1; i < parent->children_num; i++) {
        new_inserting_node->keys[i - ((parent->children_num - 1) / 2 + 1)] = parent->keys[i];
        new_inserting_node->children[i - ((parent->children_num - 1) / 2 + 1)] = parent->children[i];

        parent->children[i] = NULL;
        new_inserting_node->children[i - ((parent->children_num - 1) / 2 + 1)]->parent = new_inserting_node;

        new_inserting_node->keys_num++;
        parent->keys_num--;
    }
    fusion_tree_elem_t new_inserting_elem = parent->keys[(parent->children_num - 1) / 2];
    new_inserting_node->children[new_inserting_node->keys_num] = inserting_node;
    inserting_node->parent = new_inserting_node;

    return FusionTreeInsertToParent(parent, new_inserting_node, new_inserting_elem);
}
