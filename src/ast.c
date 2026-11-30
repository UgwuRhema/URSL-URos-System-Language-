#include "ast.h"
#include "types.h"
#include <stdlib.h>
#include <string.h>

void
add_child(struct ast_node_t *parent, 
          struct ast_node_t *child)
{
    /*if its full*/
    if (parent->child_count >= parent->child_capacity)
    {
        parent->child_capacity = parent->child_capacity == 0 ? 4
            : parent->child_capacity + 2;
        parent->children = (struct ast_node_t **)realloc(parent->children, 
                        parent->child_capacity * sizeof(struct ast_node_t *));
    }
    /*push and increment*/
    parent->children[parent->child_count++] = child;
}

struct ast_node_t *
ast_struct_decl(const char *name)
{
    if (!name) return NULL;
    /*make new node*/
    struct ast_node_t *na = (struct ast_node_t *)malloc(sizeof(*na));
    if (!na) return NULL; 
    na->type = STRUCT_DECL;
    /*duplicate name*/
    na->variant.decl.struct_decl.name = strdup(name);
    if (!na->variant.decl.struct_decl.name)
    {
        /*be sure to free to avoid leaks*/
        free(na);
        return NULL;
    }
    return na;
}

struct ast_node_t *
ast_member_decl(const char *str, struct type_ref_t type)
{
    if (!str) return NULL;
    struct ast_node_t *nn = (struct ast_node_t *)malloc(sizeof(*nn));
    if (!nn) return NULL;
    nn->type = MEMBER_DECL;
    nn->variant.decl.member_decl.name =  strdup(str);
    if (!nn->variant.decl.member_decl.name)
    {
        free(nn);
        return NULL;
    }
    nn->variant.decl.member_decl.data_type = type;
    return nn;
}
