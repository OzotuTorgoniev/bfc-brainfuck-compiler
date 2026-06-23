#include "lexer.h"

char next_char(Lexer *lx) {
    return lx->src[lx->i++] ;
}

char peek_char(Lexer *lx) {
    return lx->src[lx->i];
}
