#ifndef LEXER_H
#define LEXER_H

typedef struct {
    const char *src;
    int i;
} Lexer;

char next_char(Lexer *lx);
char peek_char(Lexer *lx);

#endif
