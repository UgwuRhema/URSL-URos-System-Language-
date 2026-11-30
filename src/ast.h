#ifndef URSL_AST_H
#define URSL_AST_H

enum ast_type_t
{

};

struct ast_node_t
{
	enum ast_type_t type;
	union {
		struct {
				
		} struct_defn;	
	} variant;
	struct ast_node_t *left;
	struct ast_node_t *right;
};

#endif
