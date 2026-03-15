// working out the node structures before writing the parser logic.
// not 100% sure the union approach is the cleanest but it avoids
// a separate malloc for every sub-field so keeping it for now.

#ifndef AST_H
#define AST_H

typedef enum {
    AST_PROGRAM,

    /* declarations */
    AST_FUNC_DEF,
    AST_VAR_DECL,
    AST_PARAM,

    /* statements */
    AST_BLOCK,
    AST_IF,
    AST_WHILE,
    AST_RETURN,
    AST_ASSIGN,
    AST_EXPR_STMT,

    /* expressions */
    AST_BINOP,
    AST_UNOP,
    AST_CALL,       /* function call */
    AST_NUMBER,
    AST_CHAR_LIT,
    AST_IDENT,
} ASTNodeType;

/* forward declaration so the struct can reference itself */
typedef struct ASTNode ASTNode;

struct ASTNode {
    ASTNodeType type;
    int         line;   /* for error messages later */

    union {
        /* AST_BINOP / AST_UNOP */
        struct {
            ASTNode *left;
            ASTNode *right; /* NULL for unary */
            int      op;    /* token type used as op code, a bit hacky but fine */
        } binop;

        /* AST_NUMBER */
        struct {
            int value;
        } number;

        /* AST_CHAR_LIT */
        struct {
            char value;
        } char_lit;

        /* AST_IDENT / AST_VAR_DECL */
        struct {
            char name[128];
            int  data_type; /* token type: TOK_INT, TOK_CHAR etc */
            ASTNode *init;  /* initializer expression, can be NULL */
        } var;

        /* AST_IF */
        struct {
            ASTNode *cond;
            ASTNode *then_block;
            ASTNode *else_block; /* NULL if no else */
        } if_stmt;

        /* AST_WHILE */
        struct {
            ASTNode *cond;
            ASTNode *body;
        } while_stmt;

        /* AST_RETURN */
        struct {
            ASTNode *expr; /* NULL for bare return; */
        } ret;

        /* AST_FUNC_DEF */
        struct {
            char     name[128];
            int      return_type;
            ASTNode *params;    /* linked list via next_sibling */
            ASTNode *body;
        } func;

        /* AST_CALL */
        struct {
            char     name[128];
            ASTNode *args;      /* linked list via next_sibling */
        } call;

        /* AST_BLOCK / AST_PROGRAM -- list of child statements */
        struct {
            ASTNode *children;  /* linked list via next_sibling */
        } block;

    } data;

    /* simple singly-linked list for sequences (params, args, stmts) */
    ASTNode *next_sibling;
};

ASTNode *create_node(int type);

#endif
