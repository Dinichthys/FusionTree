#ifndef SRC_B_TREE_VERIFICATION_H
#define SRC_B_TREE_VERIFICATION_H

#include "structs.h"

enum BTreeError {
    B_TREE_ERROR_SUCCESS                 = 0,
    B_TREE_ERROR_STANDARD_ERRNO          = 1,
    B_TREE_ERROR_TREE_IS_NULL            = 2,
    B_TREE_ERROR_T_IS_ZERO               = 3,
    B_TREE_ERROR_ROOT_IS_NULL            = 4,
    B_TREE_ERROR_SMALL_NODE_SIZE         = 5,
    B_TREE_ERROR_BIG_NODE_SIZE           = 6,
    B_TREE_ERROR_NODE_KEYS_UNSORTED  = 7,
    B_TREE_ERROR_NODE_IS_NULL            = 8,
    B_TREE_ERROR_LEAF_WITH_CHILDREN      = 9,
    B_TREE_ERROR_UNKNOWN                 = 32,
};

const char* b_tree_strerror(const enum BTreeError error);
enum BTreeError b_tree_verify(const b_tree_t* const tree);

#endif /*B_TREE_VERIFICATION_H*/
