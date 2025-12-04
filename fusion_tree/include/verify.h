#ifndef FUSION_TREE_VERIFY_H
#define FUSION_TREE_VERIFY_H

#include "fusion.h"

enum FusionTreeError {
    kDoneFusionTree,

    kNullPtrTreeFusionTree,
    kNullRankFusionTree,
    kNullPtrRootFusionTree,
    kNullPtrNodeFusionTree,
    kInvalidParentFusionTree,
    kInvalidKeysNumFusionTree,
    kInvalidChildrenArrayFusionTree,
    kInvalidKeyOrderInNodeFusionTree,
};

FusionTreeError FusionTreeVerify(const fusion_tree_t* t);
void PrintError(FILE* file, FusionTreeError error);

#endif // FUSION_TREE_VERIFY_H
