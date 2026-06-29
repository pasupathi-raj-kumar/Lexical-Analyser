#include "main.h"
int error_checking_variables(char buffer[]);
void brace(char *filename);
int main(int argc, char *argv[])
{

   
    if (argc != 2)
    {
        printf("Usage: %s <source-file>\n", argv[0]);
        return 1;
    }
    char *addr = strstr(argv[1],".c");
    if(addr == NULL)
    {
        printf("Please provide a valid C source file with .c extension\n");
        return 1;
    }
    else  if(strcmp(addr,".c") != 0)
    {
        printf("Please provide a valid C source file with .c extension\n");
        return 1;
    }
    
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL)
    {
        perror("Error opening file");
        return 1;
    }
    char ch;
    while(ch = fgetc(fp))
    {
        if(ch == '#')
        {
            // Handle preprocessor directives
            char preprocessor[100];
            int index = 0;
            preprocessor[index++] = ch; // Add the '#'
            while((ch = fgetc(fp)) != '\n' && ch != EOF)
            {
                preprocessor[index++] = ch;
            }
            preprocessor[index] = '\0';
           // printf("Preprocessor Directive: %s\n", preprocessor); // Skip printing preprocessor directives
        }
        else
        {
            ungetc(ch, fp); // Put the character back for further processing
            break;
        }
    }

    //After skipping preprocessor directives
    while(ch = fgetc(fp))
    {
        if(ch != EOF)
        {
            if(ch == '#')
            {
                // Skip user-defined macros and preprocessor directives (e.g. #define, #pragma)
                while((ch = fgetc(fp)) != '\n' && ch != EOF);
                continue;
            }
            else if(ch == ' ' || ch == '\n' || ch == '\t' || ch == '/')
            {
                // Handle single-line comments
                if(ch == '/')
                {
                    char comment[100];
                    int index = 0;
                    comment[index++] = ch; // Add the first '/'
                    ch = fgetc(fp);
                    comment[index++] = ch; // Add the second '/'
                    while((ch = fgetc(fp)) != '\n' && ch != EOF)
                    {
                        comment[index++] = ch;
                    }
                    comment[index] = '\0';
                   // printf("Single-line Comment: %s\n", comment); // Skip printing comments
                }
                else if(ch == '*')
                {
                    // Handle multi-line comments
                    char comment[500];
                    int index = 0;
                    comment[index++] = '/'; // Add the first '/'
                    comment[index++] = ch; // Add the '*'
                    char prev_ch = '\0';
                    while((ch = fgetc(fp)) != EOF)
                    {
                        comment[index++] = ch;
                        if(prev_ch == '*' && ch == '/')
                        {
                            break; // End of multi-line comment
                        }
                        prev_ch = ch;
                    }
                    comment[index] = '\0';
                    //printf("Multi-line Comment: %s\n", comment);
                }
                // Ignore whitespace
                continue;
            }
            else if(ch >= 'a' && ch <= 'z' || ch >= 'A' && ch <= 'Z' || ch >= '0' && ch <= '9' || ch == '_' )
            {
                // Accumulate characters for identifiers/keywords
                char buffer[100];
                int index = 0, flag = 0;
                while((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '_' || ch == '.')
                {
                    buffer[index++] = ch;
                    ch = fgetc(fp);  
                }
                buffer[index] = '\0';
        
                 ungetc(ch, fp); // Put the character back for further processing
        
                if(iskeyword(buffer))
                {
                    printf("Keyword: %s\n", buffer);
                }
                else if(buffer[0] >= '0' && buffer[0] <= '9')
                {
                    if((error_checking(buffer)) == 0 )
                    {
                        printf("Number: %s\n", buffer);
                    }
                }
                else if(error_checking_variables(buffer) == 0)
                {
                    printf("Identifier: %s\n", buffer);
                }
                
            }   
            else if(issymbol(ch))
            {
                // Handle symbols
                printf("Symbol: %c\n", ch);
            }
            else if(isoperator(ch))
            {
                // Handle operators
                char buf[3];
                char op = fgetc(fp);
                if(isoperator(op))
                {
                    buf[0] = ch;
                    buf[1] = op;
                    buf[2] = '\0';
                    printf("Operator: %s\n", buf);
                }
                else
                {
                    printf("Operator: %c\n", ch);
                    ungetc(op, fp);
                }
               
            }
            else if(ch == '\"')
            {
                // Handle string literals
                char str_literal[500];
                int index = 0;
                int terminated = 0;
                str_literal[index++] = ch; // Add the opening quote
                while((ch = fgetc(fp)) != EOF)
                {
                    if(ch == '\n' || ch == EOF)
                    {
                        // Unterminated string literal
                        printf("\033[0;31mError: Missing closing quote for string literal\033[0m\n");
                        break;
                    }
                    if(ch == '\\')
                    {
                        str_literal[index++] = ch;
                        ch = fgetc(fp); // skip escaped char
                        if(ch == EOF) break;
                        str_literal[index++] = ch;
                    }
                    else if(ch == '\"')
                    {
                        str_literal[index++] = ch; // closing quote
                        terminated = 1;
                        break;
                    }
                    else
                    {
                        str_literal[index++] = ch;
                    }
                }
                str_literal[index] = '\0';
                if(terminated)
                    printf("String Literal: %s\n", str_literal);
            }
            else if(ch == '\'')
            {
                // Handle character literals
                char char_literal = fgetc(fp);

                if(char_literal == '\\')
                {
                    // Escape sequence: '\n', '\t', '\0', '\\', '\'', '\"'
                    char escape_char = fgetc(fp);
                    if(escape_char == 'n' || escape_char == 't' || escape_char == '0' ||
                       escape_char == '"' || escape_char == '\'' || escape_char == '\\' ||
                       escape_char == 'r' || escape_char == 'a' || escape_char == 'b')
                    {
                        char closing_quote = fgetc(fp);
                        if(closing_quote == '\'')
                        {
                            printf("Character Literal: '\\%c'\n", escape_char);
                        }
                        else
                        {
                            printf("\033[0;31mError: Missing closing quote for character literal\033[0m\n");
                            ungetc(closing_quote, fp);
                        }
                    }
                    else
                    {
                        printf("\033[0;31mError: Invalid escape sequence '\\%c' in character literal\033[0m\n", escape_char);
                    }
                }
                else if(char_literal == '\'')
                {
                    // Empty literal: ''
                    printf("\033[0;31mError: Empty character literal ''\033[0m\n");
                }
                else if(char_literal == '\n' || char_literal == EOF)
                {
                    printf("\033[0;31mError: Unterminated character literal\033[0m\n");
                }
                else
                {
                    // Normal single character — must be followed by closing quote
                    char next = fgetc(fp);
                    if(next == '\'')
                    {
                        printf("Character Literal: '%c'\n", char_literal);
                    }
                    else
                    {
                        // Multi-character literal like 'sa' or missing closing quote
                        printf("\033[0;31mError: Multi-character or missing closing quote in character literal\033[0m\n");
                        ungetc(next, fp); // put back so tokenizer continues normally
                    }
                }
            }
        }
        else if(ch == -1) 
        {  
            printf("End of File reached.\n");
            break;
        }
    }
    brace(argv[1]);
    fclose(fp);
    return 0;
}
