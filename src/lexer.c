#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "../include/lexer.h"

static const char *src_ptr  = NULL;
static int         cur_line = 1;

void init_lexer(const char *src)
{
    src_ptr  = src;
    cur_line = 1;
}

/* peek without consuming */
static char peek(void)
{
    return *src_ptr;
}

/* advance to next char */
static char advance(void)
{
    char c = *src_ptr++;
    if (c == '\n') cur_line++;
    return c;
}

static void skip_whitespace_and_comments(void)
{
    for (;;) {
        /* skip spaces/tabs/newlines */
        while (peek() != '\0' && isspace((unsigned char)peek()))
            advance();

        /* single-line comment */
        if (peek() == '/' && *(src_ptr + 1) == '/') {
            while (peek() != '\0' && peek() != '\n')
                advance();
            continue;
        }

        /* block comment -- TODO: handle nested? probably not needed */
        if (peek() == '/' && *(src_ptr + 1) == '*') {
            advance(); advance(); /* eat / and * */
            while (!(peek() == '*' && *(src_ptr + 1) == '/') && peek() != '\0')
                advance();
            if (peek() != '\0') { advance(); advance(); } /* eat * and / */
            continue;
        }

        break;
    }
}

static TokenType check_keyword(const char *s)
{
    if (strcmp(s, "int")    == 0) return TOK_INT;
    if (strcmp(s, "char")   == 0) return TOK_CHAR;
    if (strcmp(s, "void")   == 0) return TOK_VOID;
    if (strcmp(s, "if")     == 0) return TOK_IF;
    if (strcmp(s, "else")   == 0) return TOK_ELSE;
    if (strcmp(s, "while")  == 0) return TOK_WHILE;
    if (strcmp(s, "return") == 0) return TOK_RETURN;
    return TOK_IDENTIFIER;
}

Token get_next_token(void)
{
    Token tok;
    tok.line = cur_line;
    tok.lexeme[0] = '\0';

    skip_whitespace_and_comments();

    if (peek() == '\0') {
        tok.type = TOK_EOF;
        strcpy(tok.lexeme, "EOF");
        return tok;
    }

    char c = peek();

    /* number literal */
    if (isdigit((unsigned char)c)) {
        int i = 0;
        while (isdigit((unsigned char)peek()) && i < MAX_LEXEME_LEN - 1)
            tok.lexeme[i++] = advance();
        tok.lexeme[i] = '\0';
        tok.type = TOK_NUMBER;
        return tok;
    }

    /* identifier or keyword */
    if (isalpha((unsigned char)c) || c == '_') {
        int i = 0;
        while ((isalnum((unsigned char)peek()) || peek() == '_') && i < MAX_LEXEME_LEN - 1)
            tok.lexeme[i++] = advance();
        tok.lexeme[i] = '\0';
        tok.type = check_keyword(tok.lexeme);
        return tok;
    }

    /* char literal e.g. 'a' */
    if (c == '\'') {
        advance(); /* eat opening quote */
        int i = 0;
        while (peek() != '\'' && peek() != '\0' && i < MAX_LEXEME_LEN - 1)
            tok.lexeme[i++] = advance();
        tok.lexeme[i] = '\0';
        if (peek() == '\'') advance();
        tok.type = TOK_CHAR_LITERAL;
        return tok;
    }

    /* single-char and double-char symbols */
    advance(); /* consume c now */
    tok.lexeme[0] = c;
    tok.lexeme[1] = '\0';

    switch (c) {
        case '+': tok.type = TOK_PLUS;      break;
        case '-': tok.type = TOK_MINUS;     break;
        case '*': tok.type = TOK_STAR;      break;
        case '/': tok.type = TOK_SLASH;     break;
        case '(': tok.type = TOK_LPAREN;    break;
        case ')': tok.type = TOK_RPAREN;    break;
        case '{': tok.type = TOK_LBRACE;    break;
        case '}': tok.type = TOK_RBRACE;    break;
        case ';': tok.type = TOK_SEMICOLON; break;
        case ',': tok.type = TOK_COMMA;     break;

        case '=':
            if (peek() == '=') { advance(); strcpy(tok.lexeme, "=="); tok.type = TOK_EQ; }
            else                                                        tok.type = TOK_ASSIGN;
            break;

        case '!':
            if (peek() == '=') { advance(); strcpy(tok.lexeme, "!="); tok.type = TOK_NEQ; }
            else                                                        tok.type = TOK_BANG;
            break;

        case '<':
            if (peek() == '=') { advance(); strcpy(tok.lexeme, "<="); tok.type = TOK_LEQ; }
            else                                                        tok.type = TOK_LT;
            break;

        case '>':
            if (peek() == '=') { advance(); strcpy(tok.lexeme, ">="); tok.type = TOK_GEQ; }
            else                                                        tok.type = TOK_GT;
            break;

        default:
            fprintf(stderr, "lexer error: unrecognized character '%c' on line %d\n", c, cur_line);
            exit(1);
    }

    return tok;
}
