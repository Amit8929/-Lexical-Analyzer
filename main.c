#include <stdio.h>
#include "lexical.h"

int main()
{
    char source[] = "int a = 10; float b = a + 20;";

    printf("Source Code:\n%s\n\n", source);
    printf("Tokens:\n");

    analyze(source);

    return 0;
}