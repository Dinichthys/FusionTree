#include "../include/funcs.h"
#include "../include/structs.h"
#include "../include/verification.h"

#include <stdio.h>

static void FusionSetSignificantBits(fusion_tree_node_t* node);
static fusion_tree_elem_t FusionTreeSketch(fusion_tree_node_t* node, fusion_tree_elem_t key);
static void UpdateSketchContainer(fusion_tree_node_t* node);
size_t FusionFindSubtreeIndex(fusion_tree_node_t* node, fusion_tree_elem_t key);

//===================================CTOR DTOR======================================================

static enum FusionTreeError fusion_tree_node_ctor_(fusion_tree_node_t** node, size_t t, bool is_leaf);
static enum FusionTreeError fusion_tree_node_dtor_(fusion_tree_node_t* node);
static enum FusionTreeError fusion_tree_dtor_rec_ (fusion_tree_node_t* node);

enum FusionTreeError fusion_tree_ctor(fusion_tree_t* tree, size_t t)
{
    tree->t = t;
    fusion_tree_node_ctor_(&tree->root, t, true);

    return FUSION_TREE_ERROR_SUCCESS;
}

enum FusionTreeError fusion_tree_dtor(fusion_tree_t* tree)
{
    fusion_tree_dtor_rec_(tree->root);

    return FUSION_TREE_ERROR_SUCCESS;
}

static enum FusionTreeError fusion_tree_dtor_rec_(fusion_tree_node_t* node)
{
    if (!node)
    {
        return FUSION_TREE_ERROR_SUCCESS;
    }

    if (!node->is_leaf)
    {
        for (size_t child_ind = 0; child_ind < node->keys_cnt + 1; ++child_ind)
        {
            fusion_tree_dtor_rec_(node->children[child_ind]);
        }
    }

    fusion_tree_node_dtor_(node);

    return FUSION_TREE_ERROR_SUCCESS;
}

static enum FusionTreeError fusion_tree_node_ctor_(fusion_tree_node_t** node, size_t t, bool is_leaf)
{
    *node = (fusion_tree_node_t*) calloc(1, sizeof(**node));

    if (!(*node)) {
        fprintf(stderr, "Can't calloc node\n");
        return FUSION_TREE_ERROR_STANDARD_ERRNO;
    }

    (*node)->is_leaf = is_leaf;
    (*node)->keys_cnt = 0;

    const size_t max_keys_cnt = 2 * t - 1;
    (*node)->keys = (fusion_tree_elem_t*) calloc(max_keys_cnt, sizeof(*(*node)->keys));

    if (!(*node)->keys) {
        fprintf(stderr, "Can't calloc node->keys\n");
        return FUSION_TREE_ERROR_STANDARD_ERRNO;
    }

    if (!is_leaf)
    {
        const size_t max_children_cnt = max_keys_cnt + 1;
        (*node)->children = (fusion_tree_node_t**) calloc(max_children_cnt, sizeof(*(*node)->children));

        if (!(*node)->children) {
            fprintf(stderr, "Can't calloc node->children\n");
            return FUSION_TREE_ERROR_STANDARD_ERRNO;
        }
    }
    else
    {
        (*node)->children = NULL;
    }

    (*node)->mask = 0;
    (*node)->sketch_container = 0;

    return FUSION_TREE_ERROR_SUCCESS;
}

static enum FusionTreeError fusion_tree_node_dtor_(fusion_tree_node_t* node)
{
    free(node->keys);
    free(node->children);

    free(node);

    return FUSION_TREE_ERROR_SUCCESS;
}

//===================================INSERT=========================================================

static bool fusion_tree_node_is_full_(const fusion_tree_node_t* const node, size_t t);
static enum FusionTreeError fusion_tree_node_insert_to_leaf_ (fusion_tree_node_t* const node, size_t key_ind, fusion_tree_elem_t key);
static enum FusionTreeError fusion_tree_insert_rec_(fusion_tree_node_t* node, fusion_tree_t* tree, fusion_tree_elem_t key);
static enum FusionTreeError fusion_tree_split_child_(fusion_tree_node_t* parent, size_t child_ind, size_t t);

enum FusionTreeError fusion_tree_insert(fusion_tree_t* tree, fusion_tree_elem_t key)
{
    if (!tree->root) {
        fusion_tree_node_ctor_(&tree->root, tree->t, true);
        tree->root->keys[0] = key;
        tree->root->keys_cnt = 1;
        UpdateSketchContainer(tree->root);
        return FUSION_TREE_ERROR_SUCCESS;
    }

    if (fusion_tree_node_is_full_(tree->root, tree->t))
    {
        fusion_tree_node_t* new_root = NULL;
        fusion_tree_node_ctor_(&new_root, tree->t, false);
        new_root->children[0] = tree->root;
        tree->root = new_root;
        fusion_tree_split_child_(new_root, 0, tree->t);
    }

    fusion_tree_insert_rec_(tree->root, tree, key);

    return FUSION_TREE_ERROR_SUCCESS;
}

enum FusionTreeError fusion_tree_insert_rec_(fusion_tree_node_t* node, fusion_tree_t* tree, fusion_tree_elem_t key)
{
    if (node->is_leaf)
    {
        // ТУТ
        size_t key_ind = FusionFindSubtreeIndex(node, key);

        fusion_tree_node_insert_to_leaf_(node, key_ind, key);
    }
    else
    {
        // ТУТ
        size_t child_ind = FusionFindSubtreeIndex(node, key);

        if (fusion_tree_node_is_full_(node->children[child_ind], tree->t))
        {
            fusion_tree_split_child_(node, child_ind, tree->t);

            if (key > node->keys[child_ind])
                child_ind++;
        }

        fusion_tree_insert_rec_(node->children[child_ind], tree, key);
    }

    return FUSION_TREE_ERROR_SUCCESS;
}

static bool fusion_tree_node_is_full_(const fusion_tree_node_t* const node, size_t t)
{
    return node->keys_cnt >= 2 * t - 1;
}

static enum FusionTreeError fusion_tree_node_insert_to_leaf_(fusion_tree_node_t* const node, size_t key_ind, fusion_tree_elem_t key)
{
    for (size_t shift_ind = node->keys_cnt; shift_ind > key_ind; --shift_ind)
    {
        node->keys[shift_ind] = node->keys[shift_ind - 1];
    }
    node->keys[key_ind] = key;
    ++node->keys_cnt;

    UpdateSketchContainer(node);

    return FUSION_TREE_ERROR_SUCCESS;
}

static enum FusionTreeError fusion_tree_split_child_(fusion_tree_node_t* parent, size_t child_ind, size_t t)
{
    fusion_tree_node_t* full_child = parent->children[child_ind];

    fusion_tree_node_t* new_child = NULL;
    fusion_tree_node_ctor_(&new_child, t, full_child->is_leaf);

    new_child->keys_cnt = t - 1;

    for (size_t key_ind = 0; key_ind < new_child->keys_cnt; ++key_ind) {
        new_child->keys[key_ind] = full_child->keys[key_ind + t];
    }

    if (!full_child->is_leaf)
    {
        for (size_t child_ptr_ind = 0; child_ptr_ind < new_child->keys_cnt + 1; ++child_ptr_ind) {
            new_child->children[child_ptr_ind] = full_child->children[child_ptr_ind + t];
        }
    }
    full_child->keys_cnt = t - 1;

    for (size_t shift_ind = parent->keys_cnt; shift_ind > child_ind; --shift_ind)
        parent->children[shift_ind + 1] = parent->children[shift_ind];
    parent->children[child_ind + 1] = new_child;


    for (size_t shift_ind = parent->keys_cnt; shift_ind > child_ind; --shift_ind)
        parent->keys[shift_ind] = parent->keys[shift_ind - 1];
    parent->keys[child_ind] = full_child->keys[t - 1];

    parent->keys_cnt++;

    UpdateSketchContainer(parent);
    UpdateSketchContainer(full_child);
    UpdateSketchContainer(new_child);

    return FUSION_TREE_ERROR_SUCCESS;
}

//===================================DELETE=========================================================

static enum FusionTreeError fusion_tree_delete_from_node(fusion_tree_node_t* node, fusion_tree_t* tree, fusion_tree_elem_t key);
static enum FusionTreeError fusion_tree_delete_from_leaf(fusion_tree_node_t* node, size_t key_ind);
static enum FusionTreeError fusion_tree_delete_from_internal(fusion_tree_node_t* node, size_t key_ind, fusion_tree_t* tree);
static enum FusionTreeError fusion_tree_merge_children(fusion_tree_node_t* parent, size_t child_ind);
static enum FusionTreeError fusion_tree_borrow_from_left(fusion_tree_node_t* parent, size_t child_ind);
static enum FusionTreeError fusion_tree_borrow_from_right(fusion_tree_node_t* parent, size_t child_ind);
static enum FusionTreeError fusion_tree_fill_child(fusion_tree_node_t* parent, size_t child_ind, size_t t);
static fusion_tree_elem_t fusion_tree_get_predecessor(fusion_tree_node_t* node, size_t key_ind);
static fusion_tree_elem_t fusion_tree_get_successor(fusion_tree_node_t* node, size_t key_ind);

enum FusionTreeError fusion_tree_delete(fusion_tree_t* tree, fusion_tree_elem_t key)
{
    if (!tree->root) {
        return FUSION_TREE_ERROR_SUCCESS;
    }

    fusion_tree_delete_from_node(tree->root, tree, key);

    if (tree->root->keys_cnt == 0) {
        fusion_tree_node_t* old_root = tree->root;

        if (tree->root->is_leaf) {
            tree->root = NULL;
        } else {
            tree->root = tree->root->children[0];
        }

        fusion_tree_node_dtor_(old_root);
    }

    UpdateSketchContainer(tree->root);

    return FUSION_TREE_ERROR_SUCCESS;
}

static enum FusionTreeError fusion_tree_delete_from_node(fusion_tree_node_t* node, fusion_tree_t* tree, fusion_tree_elem_t key)
{
    // ТУТ
    size_t key_ind = FusionFindSubtreeIndex(node, key);

    if (key_ind < node->keys_cnt && node->keys[key_ind] == key) {
        if (node->is_leaf) {
            return fusion_tree_delete_from_leaf(node, key_ind);
        } else {
            return fusion_tree_delete_from_internal(node, key_ind, tree);
        }
    } else {
        if (node->is_leaf) {
            return FUSION_TREE_ERROR_SUCCESS;
        }

        bool is_last_child = (key_ind == node->keys_cnt);

        if (node->children[key_ind]->keys_cnt < tree->t) {
            fusion_tree_fill_child(node, key_ind, tree->t);
        }

        if (is_last_child && key_ind > node->keys_cnt) {
            return fusion_tree_delete_from_node(node->children[key_ind - 1], tree, key);
        } else {
            return fusion_tree_delete_from_node(node->children[key_ind], tree, key);
        }
    }
}

static enum FusionTreeError fusion_tree_delete_from_leaf(fusion_tree_node_t* node, size_t key_ind)
{
    for (size_t i = key_ind; i < node->keys_cnt - 1; i++) {
        node->keys[i] = node->keys[i + 1];
    }
    node->keys_cnt--;

    return FUSION_TREE_ERROR_SUCCESS;
}

static enum FusionTreeError fusion_tree_delete_from_internal(fusion_tree_node_t* node, size_t key_ind, fusion_tree_t* tree)
{
    fusion_tree_elem_t key = node->keys[key_ind];
    fusion_tree_node_t* left_child = node->children[key_ind];
    fusion_tree_node_t* right_child = node->children[key_ind + 1];

    if (left_child->keys_cnt >= tree->t) {
        fusion_tree_elem_t predecessor = fusion_tree_get_predecessor(node, key_ind);
        node->keys[key_ind] = predecessor;
        return fusion_tree_delete_from_node(left_child, tree, predecessor);
    }

    else if (right_child->keys_cnt >= tree->t) {
        fusion_tree_elem_t successor = fusion_tree_get_successor(node, key_ind);
        node->keys[key_ind] = successor;
        return fusion_tree_delete_from_node(right_child, tree, successor);
    }

    else {
        fusion_tree_merge_children(node, key_ind);
        return fusion_tree_delete_from_node(left_child, tree, key);
    }
}

static enum FusionTreeError fusion_tree_fill_child(fusion_tree_node_t* parent, size_t child_ind, size_t t)
{
    if (child_ind > 0 && parent->children[child_ind - 1]->keys_cnt >= t) {
        fusion_tree_borrow_from_left(parent, child_ind);
    }
    else if (child_ind < parent->keys_cnt && parent->children[child_ind + 1]->keys_cnt >= t) {
        fusion_tree_borrow_from_right(parent, child_ind);
    }
    else {
        if (child_ind > 0) {
            fusion_tree_merge_children(parent, child_ind - 1);
        } else {
            fusion_tree_merge_children(parent, child_ind);
       }
    }

    return FUSION_TREE_ERROR_SUCCESS;
}

static enum FusionTreeError fusion_tree_merge_children(fusion_tree_node_t* parent, size_t child_ind)
{
    fusion_tree_node_t* left_child = parent->children[child_ind];
    fusion_tree_node_t* right_child = parent->children[child_ind + 1];

    left_child->keys[left_child->keys_cnt] = parent->keys[child_ind];
    left_child->keys_cnt++;

    for (size_t i = 0; i < right_child->keys_cnt; i++) {
        left_child->keys[left_child->keys_cnt + i] = right_child->keys[i];
    }

    if (!left_child->is_leaf) {
        for (size_t i = 0; i <= right_child->keys_cnt; i++) {
            left_child->children[left_child->keys_cnt + i] = right_child->children[i];
        }
    }

    left_child->keys_cnt += right_child->keys_cnt;

    for (size_t i = child_ind; i < parent->keys_cnt - 1; i++) {
        parent->keys[i] = parent->keys[i + 1];
    }

    for (size_t i = child_ind + 1; i < parent->keys_cnt; i++) {
        parent->children[i] = parent->children[i + 1];
    }

    parent->keys_cnt--;

    fusion_tree_node_dtor_(right_child);

    return FUSION_TREE_ERROR_SUCCESS;
}

static enum FusionTreeError fusion_tree_borrow_from_left(fusion_tree_node_t* parent, size_t child_ind)
{
    fusion_tree_node_t* child = parent->children[child_ind];
    fusion_tree_node_t* left_sibling = parent->children[child_ind - 1];

    for (size_t i = child->keys_cnt; i > 0; i--) {
        child->keys[i] = child->keys[i - 1];
    }

    if (!child->is_leaf) {
        for (size_t i = child->keys_cnt + 1; i > 0; i--) {
            child->children[i] = child->children[i - 1];
        }
    }

    child->keys[0] = parent->keys[child_ind - 1];
    child->keys_cnt++;

    if (!child->is_leaf) {
        child->children[0] = left_sibling->children[left_sibling->keys_cnt];
    }

    parent->keys[child_ind - 1] = left_sibling->keys[left_sibling->keys_cnt - 1];

    left_sibling->keys_cnt--;

    return FUSION_TREE_ERROR_SUCCESS;
}

static enum FusionTreeError fusion_tree_borrow_from_right(fusion_tree_node_t* parent, size_t child_ind)
{
    fusion_tree_node_t* child = parent->children[child_ind];
    fusion_tree_node_t* right_sibling = parent->children[child_ind + 1];

    child->keys[child->keys_cnt] = parent->keys[child_ind];
    child->keys_cnt++;

    if (!child->is_leaf) {
        child->children[child->keys_cnt] = right_sibling->children[0];
    }

    parent->keys[child_ind] = right_sibling->keys[0];

    for (size_t i = 0; i < right_sibling->keys_cnt - 1; i++) {
        right_sibling->keys[i] = right_sibling->keys[i + 1];
    }

    if (!right_sibling->is_leaf) {
        for (size_t i = 0; i < right_sibling->keys_cnt; i++) {
            right_sibling->children[i] = right_sibling->children[i + 1];
        }
    }

    right_sibling->keys_cnt--;

    return FUSION_TREE_ERROR_SUCCESS;
}

static fusion_tree_elem_t fusion_tree_get_predecessor(fusion_tree_node_t* node, size_t key_ind)
{
    fusion_tree_node_t* current = node->children[key_ind];
    while (!current->is_leaf) {
        current = current->children[current->keys_cnt];
    }

    return current->keys[current->keys_cnt - 1];
}

static fusion_tree_elem_t fusion_tree_get_successor(fusion_tree_node_t* node, size_t key_ind)
{
    fusion_tree_node_t* current = node->children[key_ind + 1];
    while (!current->is_leaf) {
        current = current->children[0];
    }

    return current->keys[0];
}

//------------------------------------------------------------------------------------------------------------

static void FusionSetSignificantBits(fusion_tree_node_t* node) {
    fusion_tree_elem_t diff = 0;
    for (size_t i = 0; i < node->keys_cnt - 1; i++) {
        for (size_t j = i + 1; j < node->keys_cnt; j++) {
            fusion_tree_elem_t tmp = node->keys[i] ^ node->keys[j];
            diff |= tmp & (tmp ^ (tmp - 1));
        }
    }

    node->mask = diff;
}

static fusion_tree_elem_t FusionTreeSketch(fusion_tree_node_t* node, fusion_tree_elem_t key) {
    fusion_tree_elem_t result = 0;
    size_t bit_pos = 0;
    fusion_tree_elem_t tmp = key & node->mask;
    for (size_t i = 0; i < sizeof(fusion_tree_elem_t) * 8; i++) {
        if (node->mask & (1UL << i)) {
            if (tmp & (1UL << i)) {
                result |= (1UL << bit_pos);
            }
            bit_pos++;
        }
    }
    return result;
}

static void UpdateSketchContainer(fusion_tree_node_t* node) {
    if (node == NULL) {
        return;
    }

    if (node->keys_cnt == 0) {
        node->mask = 0;
        node->sketch_container = 0;
        return;
    }

    FusionSetSignificantBits(node);
    fusion_tree_elem_t res = 0;
    fusion_tree_elem_t cnst = 0x0100'0000'0000'0000;
    for (size_t i = 0 ; i < node->keys_cnt; i++) {
        res += FusionTreeSketch(node, node->keys[i]) * cnst;
        cnst = cnst >> 8;
    }

    // if (node->keys_cnt > 0) {
    //     res += FusionTreeSketch(node, node->keys[0]) * 0x0100'0000;
    //     if (node->keys_cnt > 1) {
    //         res += FusionTreeSketch(node, node->keys[1]) * 0x0001'0000;
    //         if (node->keys_cnt > 2) {
    //             res += FusionTreeSketch(node, node->keys[2]) * 0x0000'0100;
    //         }
    //     }
    // }

    node->sketch_container = res;
}

size_t FusionFindSubtreeIndex(fusion_tree_node_t* node, fusion_tree_elem_t key) {
    fusion_tree_elem_t signing_bits =
        (FusionTreeSketch(node, key) * 0x0101'0101'0101'0101 + 0x8080'8080'8080'8080) - node->sketch_container;

    signing_bits = signing_bits & 0x8080'8080'8080'8080;
    size_t ret_val = 0;
    size_t shift = 63;
    for (size_t i = 0; i < 8; i++) {
        ret_val += (signing_bits >> shift) & 1;
        shift -= 8;
    }
    ret_val -= (8 - node->keys_cnt);

    if (ret_val > 8) {
        fprintf(stderr, "sum = %lu\n", ret_val + (8 - node->keys_cnt));

        fprintf(stderr, "keys_num = %lu\n", node->keys_cnt);
        for (size_t i = 0; i < node->keys_cnt; i++) {
            fprintf(stderr, "key %lu | val %lu\n", i, node->keys[i]);
        }
        return 0;
    }

    return ret_val;
}
