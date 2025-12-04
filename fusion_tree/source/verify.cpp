#include "../include/verify.h"

FusionTreeError FusionTreeVerifyNode(const fusion_node_t* node, const fusion_node_t* parent);

FusionTreeError FusionTreeVerify(const fusion_tree_t* t) {
    if (t == NULL) {
        return kNullPtrTreeFusionTree;
    }

    if (t->rank == 0) {
        return kNullRankFusionTree;
    }

    if (t->root == NULL) {
        return kNullPtrRootFusionTree;
    }

    return FusionTreeVerifyNode(t->root, NULL);
}

FusionTreeError FusionTreeVerifyNode(const fusion_node_t* node, const fusion_node_t* parent) {
    if (node == NULL) {
        return kNullPtrNodeFusionTree;
    }

    if (node->parent != parent) {
        return kInvalidParentFusionTree;
    }

    if (node->keys_num >= node->children_num) {
        return kInvalidKeysNumFusionTree;
    }

    bool correct = true;
    if (node->keys_num == 0) {
        for (size_t i = node->keys_num; i < node->children_num; i++) {
            correct = correct && (node->children[i] == NULL);
        }
        if (!correct) {
            return kInvalidChildrenArrayFusionTree;
        }
    }

    if (node->children[0] != NULL) {
        for (size_t i = 0; i < node->keys_num; i++) {
            correct = correct && (node->children[i + 1] != NULL);
        }
        if (!correct) {
            return kInvalidChildrenArrayFusionTree;
        }
    }

    for (size_t i = node->keys_num + 1; i < node->children_num; i++) {
        correct = correct && (node->children[i] == NULL);
    }
    if (!correct) {
            fprintf(stdout, "a\n");
        return kInvalidChildrenArrayFusionTree;
    }

    for (size_t i = 0; i < node->keys_num - 1; i++) {
        correct = correct && (node->keys[i] < node->keys[i + 1]);
    }
    if (!correct) {
        return kInvalidKeyOrderInNodeFusionTree;
    }

    if (node->children[0] != NULL) {
        FusionTreeError error = kDoneFusionTree;
        for (size_t i = 0; i <= node->keys_num; i++) {
            error = FusionTreeVerifyNode(node->children[i], node);
            if (error != kDoneFusionTree) {
                return error;
            }
        }
    }

    return kDoneFusionTree;
}

void PrintError(FILE* file, FusionTreeError error) {
    assert(file != NULL);

#define CASE_(error)                    \
    case error: {                       \
        fprintf(file, "%s", #error);    \
        return;                         \
    }

    switch(error) {
        CASE_(kDoneFusionTree);

        CASE_(kNullPtrTreeFusionTree);
        CASE_(kNullRankFusionTree);
        CASE_(kNullPtrRootFusionTree);
        CASE_(kNullPtrNodeFusionTree);
        CASE_(kInvalidParentFusionTree);
        CASE_(kInvalidKeysNumFusionTree);
        CASE_(kInvalidChildrenArrayFusionTree);
        CASE_(kInvalidKeyOrderInNodeFusionTree);

    default:
        fprintf(file, "Unknown error");
    }

#undef CASE_

}
