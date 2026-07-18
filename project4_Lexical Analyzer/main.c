#include <stdio.h>          
#include <string.h>         
#include <ctype.h>          
#include "colour.h"         

/* Function to check whether a word is a C keyword */

int keyword(char word[])
{
    // List of all C keywords
    char keyword[][32] = { 
        "int", "float", "double", "char", "short", "long", "switch", "case",
        "break", "default", "continue", "for", "while", "do", "if", "else",
        "enum", "sizeof", "void", "struct", "typedef", "signed", "unsigned",
        "const", "goto", "volatile", "auto", "extern", "static", "register",
        "union", "return"
    };

    // Compare the given word with every keyword
    for(int i = 0; i < 32; i++)
    {
        if(strcmp(keyword[i], word) == 0)
        {
            return 1;// Keyword found
        }
    }
    return 0;// Not a keyword
}

/* Function to check whether character is an operator */
int isoperators(char ch)
{
    char operators[] = "+ - * / % = > < ! ^ & | ~";

    for(int i = 0; i < strlen(operators); i++)
    {
        if(ch == operators[i])
        {
            return 1;
        }
    }
    return 0;
}

/* Function to check whether character is a special symbol */
int isspecials(char ch)
{
    char specials[] = "() {} [] , ; .";

    for(int i = 0; i < strlen(specials); i++)
    {
        if(ch == specials[i])
        {
            return 1;
        }
    }
    return 0;
}

/* Function to validate identifiers */
int validate_identifiers(char buffer[])
{
    // First character must be alphabet or underscore
    if(!(isalpha(buffer[0]) || buffer[0] == '_'))
    {
        return 0;
    }

    // Remaining characters should be alphabet, digit or underscore
    for(int i = 1; buffer[i] != '\0'; i++)
    {
        if(!(isalnum(buffer[i]) || buffer[i] == '_'))
        {
            return 0;
        }
    }
    return 1;
}

/* Function to validate numeric constants */
int validate_numeric(char buffer[])
{
    int i = 0;

    // Check hexadecimal number
    if(buffer[0] == '0' && (buffer[1] == 'x' || buffer[1] == 'X'))
    {
        i = 2;
        for(; buffer[i] != '\0'; i++)
        {
            if(!isxdigit(buffer[i]))
            {
                return 0;
            }
        }
    }

    // Check binary number
    else if(buffer[0] == '0' && (buffer[1] == 'b' || buffer[1] == 'B'))
    {
        i = 2;
        for(; buffer[i] != '\0'; i++)
        {
            if(buffer[i] != '0' && buffer[i] != '1')
            {
                return 0;
            }
        }
    }

    // Check octal number
    else if(buffer[0] == '0')
    {
        i = 1;
        for(; buffer[i] != '\0'; i++)
        {
            if(buffer[i] < '0' || buffer[i] > '7')
            {
                return 0;
            }
        }
    }

    // Check decimal or floating-point number
    else
    {
        int dot_count = 0;
        for(i = 0; buffer[i] != '\0'; i++)
        {
            if(buffer[i] == '.')
            {
                dot_count++;
            }
            else if(!isdigit(buffer[i]))
            {
                return 0;
            }
        }
        if(dot_count > 1)
        {
            return 0;
        }
    }
    return 1;
}

/* Function to extract tokens from source file */
void tokens(FILE *fptr)
{
    char ch;                    // Stores current character
    char buffer[50];            // Stores current token
    int i = 0;                  // Buffer index

    // Counters to check balanced brackets
    int parenthesis = 0;
    int brace = 0;
    int bracket = 0;

    // Read file character by character
    while((ch = fgetc(fptr)) != EOF)
    {
        // Check Preproccesor directive
        if(ch == '#')
        {
            buffer[0] = ch;
            i = 1;
            while((ch = fgetc(fptr)) != '\n' && ch != EOF)
            {
                buffer[i++] = ch;
            }
            buffer[i] = '\0';
            printf(GREEN "%-20s : %s\n", "Preprocessor Directive", buffer);
            i = 0;
            continue;
        }
        // Count opening parenthesis
        if(ch == '(')
        {
            parenthesis++;
        }
        // Count closing parenthesis
        else if(ch == ')')
        {
            parenthesis--;
        }
        // Count opening braces
        else if(ch == '{')
        {
            brace++;
        }
        // Count closing braces
        else if(ch == '}')
        {
            brace--;
        }
        // Count opening square brackets
        else if(ch == '[')
        {
            bracket++;
        }
        // Count closing square brackets
        else if(ch == ']')
        {
            bracket--;
        }
        // Detect string literal
        if(ch == '"')
        {
            buffer[0] = ch;
            i = 1;
            int closed = 0;

            while((ch = fgetc(fptr)) != EOF)
            {
                buffer[i++] = ch;
                if(ch == '"' && buffer[i - 2] != '\\')
                {
                    closed = 1;
                    break;
                }
            }
            buffer[i] = '\0';
            if(closed)
            {
                printf(RED "%-20s : %s\n", "String Literal is found", buffer);
            }
            else
            {
                printf(RED "%s : %s (Not Closed!)" RESET "\n", "Compiler Error", buffer);
                return;
            }
            i = 0;
        }

        // Detect character literal
        else if(ch == '\'')
        {
            buffer[0] = ch;
            i = 1;
            int closed = 0;

            while((ch = fgetc(fptr)) != EOF)
            {
                buffer[i++] = ch;
                if(ch == '\'' && buffer[i - 2] != '\\')
                {
                    closed = 1;
                    break;
                }
            }
            buffer[i] = '\0';
            if(closed)
            {
                printf(RED "%-20s : %s\n", "Character Literal is found", buffer);
            }
            else
            {
                printf(RED "%s : %s (Not Closed!)" RESET "\n", "Compiler Error", buffer);
                return;
            }
            i = 0;
        }

        // Detect comments
        else if(ch == '/')
        {
            char next = fgetc(fptr);
            // Ignore single-line comments
            if(next == '/')
            {
                while((ch = fgetc(fptr)) != '\n' && ch != EOF);
            }
            // Ignore multi-line comments
            else if(next == '*')
            {
                int closed = 0;
                while((ch = fgetc(fptr)) != EOF)
                {
                    char temp = fgetc(fptr);
                    if(ch == '*' && temp == '/')
                    {
                        closed = 1;
                        break;
                    }
                }
                if(closed)
                {
                    printf(BLUE "%-20s : /* multi-line */\n", "Comment");
                }
                else
                {
                    printf(RED_RED "%s : /* Not Closed */" RESET "\n", "Compiler Error");
                    return;
                }
            }
            // Division operator
            else
            {
                printf(YELLOW "%-20s : /\n", "Operator");
                ungetc(next, fptr);
            }
        }
        // Collect letters and digits into token buffer
        else if(isalnum(ch) || ch == '.')
        {
            buffer[i++] = ch;
        }

        else if (ch == ' ' || ch == '\n' || ch == '\t')
        {
            if(i != 0)
            {
                buffer[i] = '\0';
                if(keyword(buffer))
                {
                    printf(GREEN "%-20s : %s\n", "Keyword", buffer);
                }
                else if(isalpha(buffer[0]) || buffer[0] == '_')
                {
                    if(validate_identifiers(buffer))
                    {
                        printf(RED "%-20s : %s\n", "Identifier", buffer);
                    }
                }
                else if(isdigit(buffer[0]))
                {
                    if(validate_numeric(buffer))
                    {
                        printf(BLUE "%-20s : %s\n", "Numeric Constant", buffer);
                    }
                }
                i = 0;
            }
        }
        // Token ends here
        else
        {
            if(ch == ' ' || ch == '\n' || ch == '\t')
            {
                continue;
            }
            if(i != 0)
            {
                buffer[i] = '\0';
                if(keyword(buffer))
                {
                    printf(GREEN "%-20s : %s\n", "Keyword", buffer);
                }
                else if (isalpha(buffer[0]) || buffer[0] == '_')
                {
                    if(validate_identifiers(buffer))
                    {
                        printf(RED "%-20s : %s\n", "Identifier", buffer);
                    }
                    else
                    {
                        printf(RED_RED "%s : %s (Invalid Identifier!)" RESET "\n", "Compiler Error", buffer);
                        return;
                    }
                }
                else if(isdigit(buffer[0]))
                {
                    if(validate_numeric(buffer))
                    {
                        printf(BLUE "%-20s : %s\n", "Numeric Constant", buffer);
                    }
                    else
                    {
                        printf(RED_RED "%s : %s (Invalid Numeric!)" RESET "\n", "Compiler Error", buffer);
                        return;
                    }
                }
                i = 0;
            }

            // Detect operators
            if(isoperators(ch))
            {
                char next = fgetc(fptr);

                if ((ch == '+' && next == '+') || 
                    (ch == '-' && next == '-') || 
                    (ch == '=' && next == '=') ||
                    (ch == '>' && next == '=') ||
                    (ch == '<' && next == '=') ||
                    (ch == '!' && next == '=') ||
                    (ch == '+' && next == '=') ||
                    (ch == '-' && next == '=') ||
                    (ch == '*' && next == '=') ||
                    (ch == '/' && next == '='))
                {
                    printf(YELLOW "%-20s : %c%c\n", "Operator", ch, next);
                    continue;
                }
                printf(YELLOW "%-20s : %c\n", "Operator", ch);
                ungetc(next, fptr);
                continue;
            }

            // Detect special symbols
            else if(isspecials(ch))
            {
                printf(VIOLET "%-20s : %c\n", "Symbol", ch);
            }
        }
    }

    // Check unmatched parenthesis
    if(parenthesis > 0)
    {
        printf(RED_RED "%s : %d unclosed (" RESET "\n", "Compiler Error", parenthesis);
        return;
    }

    // Check unmatched braces
    if(brace > 0)
    {
        printf(RED_RED "%s : %d unclosed {" RESET "\n", "Compiler Error", brace);
        return;
    }

    // Check unmatched brackets
    if(bracket > 0)
    {
        printf(RED_RED "%s : %d unclosed [" RESET "\n", "Compiler Error", bracket);
        return;
    }
}

int main()
{
    FILE *fptr = NULL;// File pointer

    // Open source file
    fptr = fopen("sample_code.c", "r");

    // Check file opening
    if(fptr == NULL)
    {
        printf("Error Opening file\n");
        return 1;
    }

    // Perform lexical analysis
    tokens(fptr);

    // Close file
    fclose(fptr);
    return 0;
}