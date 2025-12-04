#include "../include/verify.h"

BTreeError BTreeVerifyNode(const node_t* node, const node_t* parent);

BTreeError BTreeVerify(const b_tree_t* t) {
    if (t == NULL) {
        return kNullPtrTreeBTree;
    }

    if (t->rank == 0) {
        return kNullRankBTree;
    }

    if (t->root == NULL) {
        return kNullPtrRootBTree;
    }

    return BTreeVerifyNode(t->root, NULL);
}

BTreeError BTreeVerifyNode(const node_t* node, const node_t* parent) {
    if (node == NULL) {
        return kNullPtrNodeBTree;
    }

    if (node->parent != parent) {
        return kInvalidParentBTree;
    }

    if (node->keys_num >= node->children_num) {
        return kInvalidKeysNumBTree;
    }

    bool correct = true;
    if (node->keys_num == 0) {
        for (size_t i = node->keys_num; i < node->children_num; i++) {
            correct = correct && (node->children[i] == NULL);
        }
        if (!correct) {
            return kInvalidChildrenArrayBTree;
        }
    }

    if (node->children[0] != NULL) {
        for (size_t i = 0; i < node->keys_num; i++) {
            correct = correct && (node->children[i + 1] != NULL);
        }
        if (!correct) {
            return kInvalidChildrenArrayBTree;
        }
    }

    for (size_t i = node->keys_num + 1; i < node->children_num; i++) {
        correct = correct && (node->children[i] == NULL);
    }
    if (!correct) {
        return kInvalidChildrenArrayBTree;
    }

    for (size_t i = 0; ((node->keys_num > 0) && (i < node->keys_num - 1)); i++) {
        correct = correct && (node->keys[i] < node->keys[i + 1]);
    }
    if (!correct) {
        return kInvalidKeyOrderInNodeBTree;
    }

    if (node->children[0] != NULL) {
        BTreeError error = kDoneBTree;
        for (size_t i = 0; i <= node->keys_num; i++) {
            error = BTreeVerifyNode(node->children[i], node);
            if (error != kDoneBTree) {
                return error;
            }
        }
    }

    return kDoneBTree;
}

void PrintError(FILE* file, BTreeError error) {
    assert(file != NULL);

#define CASE_(error)                    \
    case error: {                       \
        fprintf(file, "%s", #error);    \
        return;                         \
    }

    switch(error) {
        CASE_(kDoneBTree);

        CASE_(kNullPtrTreeBTree);
        CASE_(kNullRankBTree);
        CASE_(kNullPtrRootBTree);
        CASE_(kNullPtrNodeBTree);
        CASE_(kInvalidParentBTree);
        CASE_(kInvalidKeysNumBTree);
        CASE_(kInvalidChildrenArrayBTree);
        CASE_(kInvalidKeyOrderInNodeBTree);

    default:
        fprintf(file, "Unknown error");
    }

#undef CASE_

}
