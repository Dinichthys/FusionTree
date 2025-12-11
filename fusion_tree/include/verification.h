#ifndef FUSION_TREE_VERIFICATION_H
#define FUSION_TREE_VERIFICATION_H

#include "structs.h"

enum FusionTreeError
{
    FUSION_TREE_ERROR_SUCCESS                 = 0,
    FUSION_TREE_ERROR_STANDARD_ERRNO          = 1,
    FUSION_TREE_ERROR_TREE_IS_NULL            = 2,
    FUSION_TREE_ERROR_T_IS_ZERO               = 3,
    FUSION_TREE_ERROR_ROOT_IS_NULL            = 4,
    FUSION_TREE_ERROR_SMALL_NODE_SIZE         = 5,
    FUSION_TREE_ERROR_BIG_NODE_SIZE           = 6,
    FUSION_TREE_ERROR_NODE_KEYS_UNSORTED      = 7,
    FUSION_TREE_ERROR_NODE_IS_NULL            = 8,
    FUSION_TREE_ERROR_LEAF_WITH_CHILDREN      = 9,
    FUSION_TREE_ERROR_UNKNOWN                 = 32,
};

const char* fusion_tree_strerror(const enum FusionTreeError error);
enum FusionTreeError fusion_tree_verify(const fusion_tree_t* const tree);

#endif /*FUSION_TREE_VERIFICATION_H*/
