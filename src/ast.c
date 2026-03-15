#include <stdlib.h>
#include "../include/ast.h"

/* TODO: implement node allocation -- need to think about whether to use
   a memory pool here. 8051 has very little RAM so this might matter later */
ASTNode *create_node(int type)
{
    (void)type;
    return NULL;
}
