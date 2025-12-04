#ifndef B_TREE_VERIFY_H
#define B_TREE_VERIFY_H

#include "b_tree.h"

enum BTreeError {
    kDoneBTree,

    kNullPtrTreeBTree,
    kNullRankBTree,
    kNullPtrRootBTree,
    kNullPtrNodeBTree,
    kInvalidParentBTree,
    kInvalidKeysNumBTree,
    kInvalidChildrenArrayBTree,
    kInvalidKeyOrderInNodeBTree,
};

BTreeError BTreeVerify(const b_tree_t* t);
void PrintError(FILE* file, BTreeError error);

#endif // B_TREE_VERIFY_H
