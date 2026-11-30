#ifndef URSL_AST_H
#define URSL_AST_H

#include "types.h"

/*for now this is our ast.h*/
enum ast_type_t
{
    DECL, /*what we need most for our current goal*/
    EXPR,
    STMT,
};

/*robust Abstract Syntax Tree Node*/
struct ast_node_t
{
	enum ast_type_t type;
	union {
        union {
            struct {
                char *name; /*struct name*/
            } struct_decl;
            struct {
                char *name; /*member decl*/
                enum type_kind_t data_type; /*but what if
                it is a non-primitive type, like another 
                struct object/instance?*/
                /*ohh, TY_NAMED handles that*/
            } member_decl;
        } decl;
	} variant;
    struct ast_node_t **children;
};

#endif
