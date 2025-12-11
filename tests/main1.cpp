#include <stdlib.h>
#include <malloc.h>
#include <assert.h>
#include <x86intrin.h>

#include "../b_tree/include/b_tree.h"
#include "../b_tree/include/insert.h"
#include "../b_tree/include/delete.h"
#include "../b_tree/include/dump.h"
#include "../b_tree/include/verify.h"
#include "../b_tree/include/find.h"

#include "../fusion_tree/include/fusion.h"
#include "../fusion_tree/include/insert.h"
#include "../fusion_tree/include/delete.h"
#include "../fusion_tree/include/dump.h"
#include "../fusion_tree/include/verify.h"
#include "../fusion_tree/include/find.h"

int main() {
    b_tree_t btree = {NULL, 2};
    fusion_tree_t fusion_tree = {NULL, 2};

    for (b_tree_elem_t i = 0; i < 10'000; i++) {
        BTreeInsert(&btree, i);
        // BTreeDump(&btree);
    }
    for (b_tree_elem_t i = 0; i < 10'000; i++) {
        BTreeError error = BTreeDelete(&btree, i);
        if (error != kDoneBTree) {
            PrintError(stdout, error);
            fprintf(stdout, "\n");
        }
    }

    // for (fusion_tree_elem_t i = 0; i < 100; i++) {
    //     FusionTreeInsert(&fusion_tree, i);
    //     FusionTreeDump(&fusion_tree);
    // }
    // unsigned int aux = 0;
    // unsigned long long start = __rdtscp(&aux);
    // for (fusion_tree_elem_t i = 0; i < 10'000; i++) {
    //     FusionTreeInsert(&fusion_tree, i);
    //     // FusionTreeDump(&fusion_tree);
    // }
    // fprintf(stderr, "%llu \n", __rdtscp(&aux) - start);
    // fprintf(stderr, "first stopped\n");
    // start = __rdtscp(&aux);
    // for (b_tree_elem_t i = 0; i < 10'000; i++) {
    //     BTreeInsert(&btree, i);
    //     // BTreeDump(&btree);
    // }
    // fprintf(stderr, "%llu \n", __rdtscp(&aux) - start);
    // fprintf(stderr, "second stopped\n");
//
//     for (b_tree_elem_t i = 0; i < 10; i++) {
//         BTreeError error = BTreeDelete(&btree, i);
//         if (error != kDoneBTree) {
//             PrintError(stdout, error);
//             fprintf(stdout, "\n");
//         }
//     }

    BTreeNodeDestruct(btree.root);
    FusionTreeNodeDestruct(fusion_tree.root);
}
