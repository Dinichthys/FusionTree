#include <stdlib.h>
#include <malloc.h>
#include <assert.h>

#include "../include/dump.h"

void FusionTreePrintNode(const fusion_node_t* node, FILE* file) {
    assert(node != NULL);
    assert(file != NULL);

    fprintf(file, "\n\t\"%p\"\n\t[\n"
                  "\t\tlabel = \""
                  "{ <f0> %p | {",
                  node, node);

    for (size_t i = 0; i < node->keys_num; i++) {
        fprintf(file, "<f%lu> %lu", i + 1, node->keys[i]);
        if (i < node->keys_num - 1) {
            fprintf(file, " | ");
        }
    }

    fprintf(file, "}}\"\n\t\tshape = \"record\"\n"
                  "\t\tcolor = \"black\"\n"
                  "\t];\n");

    for (size_t i = 0; i <= node->keys_num; i++) {
        if (node->children[i] != NULL) {
            FusionTreePrintNode(node->children[i], file);
        }
    }
}

void FusionTreePrintEdge(const fusion_node_t* node, FILE* file) {
    assert(node != NULL);
    assert(file != NULL);

    if (node->children[0] != NULL) {
        fprintf (file, "\t\"%p\":f0 -> \"%p\":f0 "
                       "[tailport = \"n\", color = \"green\"];\n\n",
                       node, node->children[0]);
    }

    if (node->parent != NULL) {
        fprintf (file, "\t\"%p\":f0 -> \"%p\""
                       "[tailport = \"n\", headport = \"n\", color = \"red\"];\n\n",
                       node, node->parent);
    }

    for (size_t i = 1; i <= node->keys_num; i++) {
        if (node->children[i] != NULL) {
            fprintf (file, "\t\"%p\":f%lu -> \"%p\":f0 "
                           "[color = \"green\"];\n\n",
                           node, i, node->children[i]);
            // fprintf (file, "\t\"%p\" -> \"%p\" "
            //                "[color = \"yellow\", constraint=false];\n\n",
            //                node->children[i - 1], node->children[i]);
        }
    }

    for (size_t i = 0; i <= node->keys_num; i++) {
        if (node->children[i] != NULL) {
            FusionTreePrintEdge(node->children[i], file);
        }
    }
}

void FusionTreeDump(const fusion_tree_t* const tree) {
    assert(tree != NULL);

    static size_t counter_dump = 0;

    FILE* dump_file = fopen ("DumpFiles/Dump_file.dot", "w");
    if (dump_file == NULL) {
        return;
    }

    static FILE* html_dump_file = fopen ("DumpFiles/Dump.html", "w");
    if (html_dump_file == NULL) {
        fclose(dump_file);
        return;
    }

    if (ftell (html_dump_file) == 0) {
        fprintf (html_dump_file, "<pre>\n<HR>\n");
    }

    fprintf (dump_file, "digraph\n{\n"
    "\tfontname = \"Helvetica,Arial,sans-serif\";\n"
    "\tnode [fontname = \"Helvetica,Arial,sans-serif\"];\n"
    "\tgraph [rankdir = \"TB\"];\n"
	"\tranksep = 1.5;\n");

    FusionTreePrintNode(tree->root, dump_file);
    FusionTreePrintEdge(tree->root, dump_file);

    fprintf(dump_file, "}");

    fclose(dump_file);

    char command [100] = "";

    sprintf (command, "dot -Tsvg DumpFiles/Dump_file.dot -o DumpFiles/Dump_file_%lu_.svg\n", counter_dump);

    if (system (command) == -1)
    {
        fclose(html_dump_file);
        return;
    }

    fprintf (html_dump_file, "<p><font size=\"%lu\"><b>Log №%lu</b></font></p>"
                             "<img src = \"Dump_file_%lu_.svg\" width = 2450>\n<HR>\n",
                             kFontSizeFusionTree, counter_dump, counter_dump);

    counter_dump++;

    // fclose(html_dump_file);

    return;
}
