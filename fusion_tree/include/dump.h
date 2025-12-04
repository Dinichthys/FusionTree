#ifndef FUSION_TREE_DUMP_H
#define FUSION_TREE_DUMP_H

#include <stdlib.h>
#include <malloc.h>
#include <assert.h>

#include "fusion.h"

static const size_t kFontSizeFusionTree = 5;

void FusionTreePrintNode(const fusion_node_t* node, FILE* file);
void FusionTreePrintEdge(const fusion_node_t* node, FILE* file);
void FusionTreeDump(const fusion_tree_t* const tree);

#endif // FUSION_TREE_DUMP_H
