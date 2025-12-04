#include "../include/insert.h"

#include "../include/verify.h"

static BTreeError BTreeNodeInsert(node_t** node_ptr, b_tree_elem_t val, size_t size, node_t* parent);
static BTreeError BTreeLeafInsert(node_t* node, b_tree_elem_t val);
static BTreeError BTreeInsertToParent(node_t* node, node_t* inserting_node, b_tree_elem_t val);

BTreeError BTreeInsert(b_tree_t* t, b_tree_elem_t val) {
    BTreeError error = BTreeVerify(t);
    if ((error != kDoneBTree) && (error != kNullPtrRootBTree)) {
        return error;
    }

    error = BTreeNodeInsert(&(t->root), val, t->rank, NULL);

    while(t->root->parent != NULL) {
        t->root = t->root->parent;
    }

    return error;
}

static BTreeError BTreeNodeInsert(node_t** node_ptr, b_tree_elem_t val, size_t rank, node_t* parent) {
    assert(node_ptr != 0);

    if (*node_ptr == NULL) {
        *node_ptr = BTreeNodeConstruct(rank);
        (*node_ptr)->keys[0] = val;
        (*node_ptr)->keys_num++;
        (*node_ptr)->parent = parent;
        return kDoneBTree;
    }

    node_t* node = *node_ptr;

    if (node->children[0] == NULL) {
        return BTreeLeafInsert(node, val);
    }

    for (size_t i = 0; i < node->keys_num; i++) {
        if (val < node->keys[i]) {
            return BTreeNodeInsert(node->children + i, val, rank, node);
        }
    }

    return BTreeNodeInsert(node->children + node->keys_num, val, rank, node);
}

static BTreeError BTreeLeafInsert(node_t* node, b_tree_elem_t val) {
    assert(node != 0);

    for (size_t i = 0; i <= node->keys_num; i++) {
        if (node->keys[i] > val) {
            b_tree_elem_t tmp = node->keys[i];
            node->keys[i] = val;
            val = tmp;
        }
    }

    node->keys[node->keys_num] = val;
    if (node->keys_num < node->children_num - 1) {
        node->keys_num++;
        return kDoneBTree;
    }

    node_t* inserting_node = BTreeNodeConstruct(node->children_num / 2);
    for (size_t i = (node->children_num - 1) / 2 + 1; i < node->children_num; i++) {
        inserting_node->keys[i - ((node->children_num - 1) / 2 + 1)] = node->keys[i];
        inserting_node->keys_num++;
        node->keys_num--;
    }
    b_tree_elem_t new_insert_elem = node->keys[(node->children_num - 1) / 2];

    return BTreeInsertToParent(node, inserting_node, new_insert_elem);
}

static BTreeError BTreeInsertToParent(node_t* node, node_t* inserting_node, b_tree_elem_t val) {
    assert(node != NULL);
    assert(inserting_node != NULL);

    if (node->parent == NULL) {
        node_t* new_root = BTreeNodeConstruct(node->children_num / 2);
        new_root->keys[0] = val;
        new_root->children[0] = node;
        new_root->children[1] = inserting_node;
        new_root->keys_num++;
        node->parent = new_root;
        inserting_node->parent = new_root;
        return kDoneBTree;
    }

    node_t* parent = node->parent;
    for (size_t i = 0; i <= parent->keys_num; i++) {
        if (parent->keys[i] > val) {
            b_tree_elem_t tmp = parent->keys[i];
            parent->keys[i] = val;
            val = tmp;
            inserting_node->parent = parent;
            node_t* node_tmp = parent->children[i];
            parent->children[i] = inserting_node;
            inserting_node = node_tmp;
        }
    }

    parent->keys[parent->keys_num] = val;

    if (parent->keys_num < parent->children_num - 1) {
        parent->children[parent->keys_num + 1] = inserting_node;
        parent->keys_num++;
        inserting_node->parent = parent;
        return kDoneBTree;
    }

    node_t* new_inserting_node = BTreeNodeConstruct(parent->children_num / 2);
    for (size_t i = (parent->children_num - 1) / 2 + 1; i < parent->children_num; i++) {
        new_inserting_node->keys[i - ((parent->children_num - 1) / 2 + 1)] = parent->keys[i];
        new_inserting_node->children[i - ((parent->children_num - 1) / 2 + 1)] = parent->children[i];

        parent->children[i] = NULL;
        new_inserting_node->children[i - ((parent->children_num - 1) / 2 + 1)]->parent = new_inserting_node;

        new_inserting_node->keys_num++;
        parent->keys_num--;
    }
    b_tree_elem_t new_inserting_elem = parent->keys[(parent->children_num - 1) / 2];
    new_inserting_node->children[new_inserting_node->keys_num] = inserting_node;
    inserting_node->parent = new_inserting_node;

    return BTreeInsertToParent(parent, new_inserting_node, new_inserting_elem);
}
