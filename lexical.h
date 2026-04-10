#ifndef LEXICAL_H
#define LEXICAL_H

typedef enum
{ 
    KEYWORD,
    IDENTIFIER,
    NUMBER,
    OPERATOR,
    SEPARATOR,
    UNKNOWN
} TokenType;

typedef struct
{
    TokenType type;
    char lexeme[50];
} Token;

void analyze(const char *source);
int isKeyword(const char *word);
void printToken(Token token);

#endif