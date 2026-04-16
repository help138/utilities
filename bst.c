#include <stdio.h>
#include <stdlib.h>
#include "inc/arena.h"
#include "inc/bTypes.h"

typedef struct bstNode bstNode;

arena* utilGlob = NULL;

struct bstNode {
    bstNode* l;
    bstNode* r;
    u64 val;
};


void initBst(){
    utilGlob = arena_create(KiB(4), 0, DEFAULT_FLAGS);
}

void cleanBst(){
    arena_destroy(utilGlob);
}

#ifdef TEST

int main(void){
    putc(10, stdout);

    initBst();

    cleanBst();
    putc(10, stdout);
    return 0;
}

#endif
