#ifndef URSL_AST_H
#define URSL_AST_H

#include "types.h"
#include <stddef.h>

/*for now this is our ast.h*/
enum ast_type_t
{
    STRUCT_DECL,/*what we need most for our current goal*/
    MEMBER_DECL,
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
                struct type_ref_t data_type;
            } member_decl;
        } decl;
	} variant;
    /*dynamic array of nodes*/
    struct ast_node_t **children;
    size_t child_count;
    size_t child_capacity;
};

/*global child adder*/
void add_child(struct ast_node_t *, struct ast_node_t *);

struct ast_node_t;
/*create a new struct decl with the name and a pointer to the head of the 
 * member list*/
struct ast_node_t *ast_member_decl(const char *, struct type_ref_t);
struct ast_node_t *ast_struct_decl(const char *);

#endif
