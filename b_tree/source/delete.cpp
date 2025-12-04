#include "../include/delete.h"

#include "../include/verify.h"

static BTreeError BTreeNodeDelete(node_t** node_ptr, b_tree_elem_t val);
static BTreeError BTreeLeafDelete(node_t** node_ptr, b_tree_elem_t val);
static BTreeError BTreeMergeAndDelete(node_t* left_node, node_t* right_node, node_t* parent, size_t deleting_idx,
                                b_tree_elem_t val);

static void BTreeMergeNode(node_t* first, node_t* second);

BTreeError BTreeDelete(b_tree_t* t, b_tree_elem_t val) {
    BTreeError error = BTreeVerify(t);
    if ((error != kDoneBTree) && (error != kNullPtrTreeBTree) && (error != kNullPtrRootBTree)) {
        return error;
    }

    return BTreeNodeDelete(&(t->root), val);
}

static BTreeError BTreeNodeDelete(node_t** node_ptr, b_tree_elem_t val) {
    assert(node_ptr != NULL);

    if (*node_ptr == NULL) {
        return kDoneBTree;
    }
    node_t* node = *node_ptr;

    if (node->children[0] == NULL) {
        return BTreeLeafDelete(node_ptr, val);
    }

    size_t deleting_idx = 0;
    while ((deleting_idx < node->keys_num) && (val > node->keys[deleting_idx])) {
        deleting_idx++;
    }

    node_t* cur_node = node->children[deleting_idx];
    if (deleting_idx == node->keys_num) {
        node_t* left_node = node->children[deleting_idx - 1];

        if (left_node->keys_num >= node->children_num / 2) {
            for (size_t i = cur_node->keys_num; i > 0; i++) {
                cur_node->keys[i] = cur_node->keys[i - 1];
                cur_node->children[i + 1] = cur_node->children[i];
            }
            cur_node->keys[0] = node->keys[deleting_idx - 1];
            cur_node->keys_num++;

            node->keys[deleting_idx - 1] = left_node->keys[left_node->keys_num - 1];
            cur_node->children[0] = left_node->children[left_node->keys_num--];
            if (cur_node->children[0] != NULL) {
                cur_node->children[0]->parent = cur_node;
            }

            return BTreeNodeDelete(node->children + deleting_idx, val);
        }

        BTreeError error = BTreeMergeAndDelete(left_node, cur_node, node, deleting_idx - 1, val);
        if (node->keys_num == 0) {
            if (node->children[0] != NULL) {node->children[0]->parent = (*node_ptr)->parent;}
            *node_ptr = node->children[0];
            node->children[0] = NULL;
            BTreeNodeDestruct(node);
        }
        return error;
    }

    node_t* right_node = node->children[deleting_idx + 1];
    if (val == node->keys[deleting_idx]) {
        if (cur_node->keys_num >= node->children_num / 2) {
            node->keys[deleting_idx] = cur_node->keys[cur_node->keys_num];
            return BTreeNodeDelete(node->children + deleting_idx, cur_node->keys[cur_node->keys_num]);
        }
        if (right_node->keys_num >= node->children_num / 2) {
            node->keys[deleting_idx] = right_node->keys[0];
            return BTreeNodeDelete(node->children + deleting_idx, right_node->keys[0]);
        }

        BTreeError error = BTreeMergeAndDelete(cur_node, right_node, node, deleting_idx, val);
        if (node->keys_num == 0) {
            if (node->children[0] != NULL) {node->children[0]->parent = (*node_ptr)->parent;}
            *node_ptr = node->children[0];
            node->children[0] = NULL;
            BTreeNodeDestruct(node);
        }
        return error;
    }

    if (cur_node->keys_num >= node->children_num / 2) {
        return BTreeNodeDelete(node->children + deleting_idx, val);
    }

    if (right_node->keys_num >= node->children_num / 2) {
        cur_node->keys[cur_node->keys_num++] = node->keys[deleting_idx];
        cur_node->children[cur_node->keys_num] = right_node->children[0];
        if (cur_node->children[cur_node->keys_num] != NULL) {
            cur_node->children[cur_node->keys_num]->parent = cur_node;
        }
        node->keys[deleting_idx] = right_node->keys[0];

        for (size_t i = 0; i < right_node->keys_num - 1; i++) {
            right_node->keys[i] = right_node->keys[i + 1];
            right_node->children[i] = right_node->children[i + 1];
        }
        right_node->children[right_node->keys_num - 1] = right_node->children[right_node->keys_num];
        right_node->children[right_node->keys_num] = NULL;
        right_node->keys_num--;

        return BTreeNodeDelete(node->children + deleting_idx, val);
    }

    BTreeError error = BTreeMergeAndDelete(cur_node, right_node, node, deleting_idx, val);
    if (node->keys_num == 0) {
        if (node->children[0] != NULL) {node->children[0]->parent = (*node_ptr)->parent;}
        *node_ptr = node->children[0];
        node->children[0] = NULL;
        BTreeNodeDestruct(node);
    }
    return error;
}

static BTreeError BTreeMergeAndDelete(node_t* left_node, node_t* right_node, node_t* parent, size_t deleting_idx,
                                      b_tree_elem_t val) {
    assert(left_node != NULL);
    assert(right_node != NULL);
    assert(parent != NULL);

    left_node->keys[left_node->keys_num] = parent->keys[deleting_idx];
    left_node->keys_num++;

    BTreeMergeNode(left_node, right_node);
    BTreeNodeDestruct(right_node);

    for (size_t i = deleting_idx; i < parent->keys_num - 1; i++) {
        parent->keys[i] = parent->keys[i + 1];
        parent->children[i + 1] = parent->children[i + 2];
    }
    parent->children[parent->keys_num] = NULL;
    parent->keys_num--;

    return BTreeNodeDelete(parent->children + deleting_idx, val);
}

static void BTreeMergeNode(node_t* first, node_t* second) {
    assert(first != NULL);
    assert(second != NULL);

    for (size_t i = 0; i < second->keys_num; i++) {
        first->keys[first->keys_num + i ] = second->keys[i];
        first->children[first->keys_num + i] = second->children[i];
        if (first->children[first->keys_num + i] != NULL) {
            first->children[first->keys_num + i]->parent = first;
        }
        second->children[i] = NULL;
    }

    first->keys_num += second->keys_num;
    first->children[first->keys_num] = second->children[second->keys_num];
    if (first->children[first->keys_num] != NULL) {
        first->children[first->keys_num]->parent = first;
    }
    second->children[second->keys_num] = NULL;
    second->keys_num = 0;
}

static BTreeError BTreeLeafDelete(node_t** node_ptr, b_tree_elem_t val) {
    assert(node_ptr != NULL);

    node_t* node = *node_ptr;
    for (size_t i = 0; i < node->keys_num; i++) {
        if (node->keys[i] == val) {
            for (size_t j = i; j < node->keys_num - 1; j++) {
                node->keys[j] = node->keys[j+1];
            }
            node->keys_num--;
        }
    }

    return kDoneBTree;
}
