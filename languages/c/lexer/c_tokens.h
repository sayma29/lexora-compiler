
#ifndef C_TOKENS_H
#define C_TOKENS_H

typedef enum {
    C_TOKEN_KEYWORD,
    C_TOKEN_IDENTIFIER,
    C_TOKEN_INTEGER,
    C_TOKEN_FLOAT,
    C_TOKEN_STRING,
    C_TOKEN_CHARACTER,
    C_TOKEN_OPERATOR,
    C_TOKEN_SEPARATOR,
    C_TOKEN_COMMENT,
    C_TOKEN_UNKNOWN
} CTokenType;

typedef struct {
    CTokenType type;
    char lexeme[256];
    int line;
} CToken;

#endif
