#include <stdio.h>
#include <stdlib.h>
#include "../include/lexer.h"

/* quick helper just so the output is readable */
static const char *tok_name(TokenType t)
{
    switch (t) {
        case TOK_NUMBER:      return "NUMBER";
        case TOK_CHAR_LITERAL:return "CHAR_LIT";
        case TOK_IDENTIFIER:  return "IDENT";
        case TOK_INT:         return "int";
        case TOK_CHAR:        return "char";
        case TOK_VOID:        return "void";
        case TOK_IF:          return "if";
        case TOK_ELSE:        return "else";
        case TOK_WHILE:       return "while";
        case TOK_RETURN:      return "return";
        case TOK_PLUS:        return "+";
        case TOK_MINUS:       return "-";
        case TOK_STAR:        return "*";
        case TOK_SLASH:       return "/";
        case TOK_EQ:          return "==";
        case TOK_NEQ:         return "!=";
        case TOK_LT:          return "<";
        case TOK_GT:          return ">";
        case TOK_LEQ:         return "<=";
        case TOK_GEQ:         return ">=";
        case TOK_BANG:        return "!";
        case TOK_ASSIGN:      return "=";
        case TOK_LPAREN:      return "(";
        case TOK_RPAREN:      return ")";
        case TOK_LBRACE:      return "{";
        case TOK_RBRACE:      return "}";
        case TOK_SEMICOLON:   return ";";
        case TOK_COMMA:       return ",";
        case TOK_EOF:         return "EOF";
        default:              return "???";
    }
}

static char *read_file(const char *path)
{
    FILE *f = fopen(path, "r");
    if (!f) { perror(path); exit(1); }

    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    rewind(f);

    char *buf = malloc(sz + 1);
    if (!buf) { fprintf(stderr, "malloc failed\n"); exit(1); }

    fread(buf, 1, sz, f);
    buf[sz] = '\0';
    fclose(f);
    return buf;
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        fprintf(stderr, "usage: %s <source.c>\n", argv[0]);
        return 1;
    }

    char *src = read_file(argv[1]);
    init_lexer(src);

    Token tok;
    do {
        tok = get_next_token();
        printf("line %3d  %-12s  '%s'\n", tok.line, tok_name(tok.type), tok.lexeme);
    } while (tok.type != TOK_EOF);

    free(src);
    return 0;
}
