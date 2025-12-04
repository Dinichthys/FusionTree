#ifndef B_TREE_DUMP_H
#define B_TREE_DUMP_H

#include <stdlib.h>
#include <malloc.h>
#include <assert.h>

#include "b_tree.h"

static const size_t kFontSizeBTree = 5;

void BTreePrintNode(const node_t* node, FILE* file);
void BTreePrintEdge(const node_t* node, FILE* file);
void BTreeDump(const b_tree_t* const tree);

#endif // B_TREE_DUMP_H
