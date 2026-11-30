%code requires {
#include "types.h" /*parser.h needs TypeRef*/
#include "ast.h"
}

%{
#include <stdio.h>
#include <stdlib.h>
#include "types.h" /*type kinds and TypeRef*/
#include "ast.h"
int yylex(void);
void yyerror(const char* s);
extern char *yytext;
extern int yylineno;
%}

%define parse.error verbose

/*token and rule values*/
%union {
    char *str;    /* TOK_IDENT text */
    double num;      /* TOK_NUM value */
    int kind;     /* TOK_PRIM_TYPE kind */
    struct type_ref_t type; /* type_specifier result */
    struct ast_node_t *node; /*for non-terminals*/
}

%token TOK_STRUCT "'%struc'"
%token <str> TOK_IDENT "'identifier'"
%token <num> TOK_NUM  "'number'"
/*one terminal for all primitives*/
%token <kind> TOK_PRIM_TYPE "'primitive type'"
%token TOK_LBRACE "'{'" 
%token TOK_RBRACE "'}'"
%token TOK_LPAREN "'('"
%token TOK_RPAREN "')'"
%token TOK_SEMICOLON "';'"
%token TOK_ASSIGN "'='"
%token TOK_ASTERISK "'*'"
%token TOK_COLON  "':'"
%token TOK_ERROR "'err'"

/*type_specifier carries a TypeRef*/
%type <type> type_specifier
%type <node> member_list member_decl struct_defn

%%

program: top_level_list
	   ;

/*left recursive CFG, grows by one struct*/
top_level_list: %empty
				| top_level_list struct_defn
				;

/*struct defn nonterminal*/
struct_defn: TOK_STRUCT TOK_IDENT TOK_LBRACE member_list TOK_RBRACE TOK_SEMICOLON {
			    $$ = ast_struct_decl($2);
                $$->children = $4->children;
                $$->child_count = $4->child_count;
				$$->child_capacity = $4->child_capacity;
				free($4); /*now useless, so we can free*/
            }
			;

member_list: %empty {
				$$ = calloc(1, sizeof(struct ast_node_t));
				$$->children = NULL;
				$$->child_count = 0;
				$$->child_capacity = 0;
			}
		   | member_list member_decl {
				/*$1 is the only list node and $2 is the new member*/
				add_child($1, $2);
				$$ = $1; /*pass it up*/
			}
		   ;

/*TODO: build AST instead of freeing*/
/*one member rule for every type*/
member_decl: TOK_IDENT type_specifier TOK_SEMICOLON {
				$$ = ast_member_decl($1, $2);
			}
			;

/*generic type rule*/
type_specifier: TOK_PRIM_TYPE {
					$$.kind = (enum type_kind_t)$1; /*$1 is the lexer kind*/
					$$.name = NULL;
					$$.pointer_depth = 0;
				}
			  | TOK_IDENT {
					$$.kind = TY_NAMED;
					$$.name = $1;
					$$.pointer_depth = 0;
				}
				/*pointer?*/
			  |	type_specifier TOK_ASTERISK {
					$$ = $1;
					++$$.pointer_depth;/*increase my number of pointers*/
				}
			  ;

%%

void yyerror(const char *str)
{
    fprintf(stderr, "urslcc: fatal: line %d: %s near '%s'\n", yylineno, str, yytext);
}

/*let's test it out*/
extern FILE *yyin;
int main(int argc, char *argv[])
{
	if (argc > 1)
	{
		FILE *fd = fopen(argv[1], "r");
		if (!fd) { 
			fprintf(stderr, "urlsc: fatal: couldn't open file '%s'\n", argv[1]); 
			return 1;
		}
		yyin = fd; /*give the file pointer our open file*/
		return yyparse();
	}
	fprintf(stderr, "urslc: fatal: no input files\n");
	return 1;
}
