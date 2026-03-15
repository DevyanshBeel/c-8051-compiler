#ifndef LEXER_H
#define LEXER_H

#define MAX_LEXEME_LEN 128

typedef enum {
    /* literals / identifiers */
    TOK_NUMBER,
    TOK_CHAR_LITERAL,
    TOK_IDENTIFIER,

    /* keywords */
    TOK_INT,
    TOK_CHAR,
    TOK_VOID,
    TOK_IF,
    TOK_ELSE,
    TOK_WHILE,
    TOK_RETURN,

    /* arithmetic */
    TOK_PLUS,
    TOK_MINUS,
    TOK_STAR,
    TOK_SLASH,

    /* relational / logical */
    TOK_EQ,       /* == */
    TOK_NEQ,      /* != */
    TOK_LT,
    TOK_GT,
    TOK_LEQ,
    TOK_GEQ,
    TOK_BANG,     /* ! */

    /* assignment */
    TOK_ASSIGN,   /* = */

    /* delimiters */
    TOK_LPAREN,
    TOK_RPAREN,
    TOK_LBRACE,
    TOK_RBRACE,
    TOK_SEMICOLON,
    TOK_COMMA,

    TOK_EOF,
    TOK_UNKNOWN
} TokenType;

typedef struct {
    TokenType type;
    char      lexeme[MAX_LEXEME_LEN];
    int       line;
} Token;

/* call this before anything else, src is the full source string */
void  init_lexer(const char *src);

/* returns the next token each call, TOK_EOF when done */
Token get_next_token(void);

#endif
