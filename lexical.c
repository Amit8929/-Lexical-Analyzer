#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "lexical.h"

/* List of all supported keywords */
char *keywords[] = {"int", "float", "char", "if", "else","while", "for", "return", "void"};

/* Total number of keywords */
int keywordCount = 9;

/* Function to check whether given word is a keyword */
int isKeyword(const char *word)
{
    /* Compare input word with each keyword */
    for (int i = 0; i < keywordCount; i++)
    {
        if (strcmp(word, keywords[i]) == 0)
            return 1;   // keyword found
    }

    return 0;   // not a keyword
}

/* Function to print token and its type */
void printToken(Token token)
{
    
    char *typeNames[] = {"KEYWORD","IDENTIFIER","NUMBER","OPERATOR","SEPARATOR","UNKNOWN"};

    printf("%-15s : %s\n", token.lexeme, typeNames[token.type]);
}

/* Main lexical analyzer function */
void analyze(const char *source)
{
    int i = 0;      // index to scan source code
    Token token;    // token structure to store result

    /* Traverse source code until end of string */
    while (source[i] != '\0')
    {
        /* Skip spaces, tabs, newlines */
        if (isspace(source[i]))
        {
            i++;
            continue;
        }

        /* Check for identifiers or keywords
           Example: int, float, variable_name */
        if (isalpha(source[i]) || source[i] == '_')
        {
            int j = 0;

            /* Read complete word */
            while (isalnum(source[i]) || source[i] == '_')
            {
                token.lexeme[j++] = source[i++];
            }

            token.lexeme[j] = '\0';  

            /* Check if word is keyword or identifier */

            if (isKeyword(token.lexeme))
                token.type = KEYWORD;
            else
                token.type = IDENTIFIER;

            printToken(token);
        }

        /* Check for numeric constants
           Example: 10, 200, 5 */
        else if (isdigit(source[i]))
        {
            int j = 0;

            /* Read complete number */
            while (isdigit(source[i]))
            {
                token.lexeme[j++] = source[i++];
            }

            token.lexeme[j] = '\0';
            token.type = NUMBER;

            printToken(token);
        }

        /* Check for operators
           Example: +, -, *, /, = */
        else if (strchr("+-*/=", source[i]))
        {
            token.lexeme[0] = source[i];
            token.lexeme[1] = '\0';
            token.type = OPERATOR;

            printToken(token);
            i++;
        }

        /* Check for separators
           Example: ; , ( ) { } */
        else if (strchr(";,(){}", source[i]))
        {
            token.lexeme[0] = source[i];
            token.lexeme[1] = '\0';
            token.type = SEPARATOR;

            printToken(token);
            i++;
        }

        /* If character does not match any known token */
        else
        {
            token.lexeme[0] = source[i];
            token.lexeme[1] = '\0';
            token.type = UNKNOWN;

            printToken(token);
            i++;
        }
    }
}