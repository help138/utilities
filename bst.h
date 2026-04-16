
#ifndef BINARY_SEARCH_TREE__H
#define BINARY_SEARCH_TREE__H 1

#include <stdio.h>
#include <stdlib.h>
#include "inc/arena.h"
#include "inc/bTypes.h"

#if !UTILITY_LIBRARY_DATA_STRUCTURE__H || BST_IMPL_ONLY

extern arena* utilGlob;
#define clean() cleanBst()
#define init() initBst()

#else

#error false path...(if !UTILITY_LIBRARY_DATA_STRUCTURE__H || BST_IMPL_ONLY)"

#endif


typedef struct bstNode bstNode;

struct bstNode {
    bstNode* l;
    bstNode* r;
    u64 val;
};

bstNode* createBstNode(u64 val);
void cleanBst();
void initBst();

#endif /* BINARY_SEARCH_TREE__H */
