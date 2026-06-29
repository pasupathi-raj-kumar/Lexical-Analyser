#include "main.h"

char operator[] = {'+', '-', '*', '/', '%', '=', '<', '>', '!', '&', '|', '^', '~'};
char symbols[] = {':', ';', ',', '(', ')', '{', '}', '[', ']'};
char *keywords[] = {
    "auto", "break", "case", "char", "const", "continue", "default", "do",
    "double", "else", "enum", "extern", "float", "for", "goto", "if",
    "int", "long", "register", "return", "short", "signed", "sizeof",
    "static", "struct", "switch", "typedef", "union", "unsigned", "void",
    "volatile", "while"
};

int issymbol(char ch)
{
    int symbols_count = sizeof(symbols) / sizeof(symbols[0]);
    for (int i = 0; i < symbols_count; i++)
    {
        if (ch == symbols[i])
        {
            return 1; // It's a symbol
        }
    }
    return 0; // Not a symbol
}


int isoperator(char ch)
{
    int operator_count = sizeof(operator) / sizeof(operator[0]);
    for (int i = 0; i < operator_count; i++)
    {
        if (ch == operator[i])
        {
            return 1; // It's an operator
        }
    }
    return 0; // Not an operator
}

int iskeyword(char buffer[])
{
    int keyword_count = sizeof(keywords) / sizeof(keywords[0]);
    for (int i = 0; i < keyword_count; i++)
    {
        if (strcmp(buffer, keywords[i]) == 0)
        {
            return 1; // It's a keyword
        }
    }
    return 0; // Not a keyword
}

int number(char buffer[])
{
    int i = 0;
    int len = strlen(buffer);
    if(buffer[len - 1] >= '0' && buffer[len - 1] <= '9')
    {
        while (buffer[i] != '\0')
        {
            if ((buffer[i] >= '0' && buffer[i] <= '9'))
            {
                i++;
            }
            else
            {
                return 0; // Not a number
            }
        
        }
        return 1; // It's a number
    }
    else
    {
        if(error_checking_variables(buffer) == 0)
        {
            printf("Identifier : %s\n", buffer);
        }
    }
}
