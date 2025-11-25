#ifndef LEXER_H
#define LEXER_H

typedef struct {
    char *value;
    const char *type;
    int line;
} Token;

void initLexer(const char *filename);
Token getNextToken();
void closeLexer();

#endif
