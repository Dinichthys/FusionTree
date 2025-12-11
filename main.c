#include <stdlib.h>
#include <stdio.h>
#include <x86intrin.h>

#include "b_tree/include/verification.h"
#include "b_tree/include/funcs.h"

#include "fusion_tree/include/verification.h"
#include "fusion_tree/include/funcs.h"

int main() {
    b_tree_t b_tree = {};
    b_tree_ctor(&b_tree, 2);

    size_t insert_num = 1000'000;

    fprintf(stderr, "First started\n");

    unsigned int aux = 0;
    unsigned long long start = __rdtscp(&aux);
    for (size_t i = 0; i < insert_num; ++i) {
        b_tree_insert(&b_tree, i);
    }
    unsigned long long end = __rdtscp(&aux);

    fprintf(stderr, "First  done at %llu\n", end - start);

    fusion_tree_t fusion_tree = {};
    fusion_tree_ctor(&fusion_tree, 2);

    fprintf(stderr, "Second started\n");

    start = __rdtscp(&aux);
    for (size_t i = 0; i < insert_num; ++i) {
        fusion_tree_insert(&fusion_tree, i);
    }
    end = __rdtscp(&aux);

    fprintf(stderr, "Second done at %llu\n", end - start);

    fprintf(stderr, "First started\n");

    start = __rdtscp(&aux);
    for (size_t i = 0; i < insert_num; ++i) {
        b_tree_insert(&b_tree, i);
    }
    end = __rdtscp(&aux);

    fprintf(stderr, "First  done at %llu\n", end - start);

    fprintf(stderr, "Second started\n");

    start = __rdtscp(&aux);
    for (size_t i = 0; i < insert_num; ++i) {
        fusion_tree_insert(&fusion_tree, i);
    }
    end = __rdtscp(&aux);

    fprintf(stderr, "Second done at %llu\n", end - start);

    fusion_tree_dtor(&fusion_tree);

    return EXIT_SUCCESS;
}
