#define _CRT_SECURE_NO_WARNINGS


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Global Array of Keywords (Obsolete)
char keywords[][6] = { "begin", "call", "const", "do", "else", "end", "even", "fi", "if", "proc", "read", "then", "var", "while", "write" };


int a;


typedef enum {
    skipsym = 1, // Skip / ignore token
    identsym, // Identifier
    numbersym, // Number
    plussym, // +
    minussym, // -
    multsym, // *
    slashsym, // /
    eqsym, // =
    neqsym, // <>
    lessym, // <
    leqsym, // <=
    gtrsym, // >
    geqsym, // >=
    lparentsym, // (
    rparentsym, // )
    commasym, // ,
    semicolonsym, // ;
    periodsym, // .
    becomessym, // :=
    beginsym, // begin
    endsym, // end
    ifsym, // if
    fisym, // fi
    thensym, // then
    whilesym, // while
    dosym, // do
    callsym, // call
    constsym, // const
    varsym, // var
    procsym, // procedure
    writesym, // write
    readsym, // read
    elsesym, // else
    evensym // even
} TokenType;

struct Lexeme {
    char Lexeme[30];
    TokenType Token;
}Lexeme;

// Tuple or dictionary like struct for comparing. Seperating all of the types of listed tokens and attaching their enums to them
struct Lexeme keywordTable[] = {
    {"begin", beginsym}, {"end", endsym}, {"if", ifsym},
    {"fi", fisym}, {"then", thensym}, {"while", whilesym},
    {"do", dosym}, {"call", callsym}, {"const", constsym},
    {"var", varsym}, {"procedure", procsym}, {"write", writesym},
    {"read", readsym}, {"else", elsesym}, {"even", evensym}
};

struct Lexeme operatorTable[] = {
    {"+", plussym}, {"-", minussym}, {"*", multsym}, {"/", slashsym}, {"=", eqsym}, {"<>", neqsym}, {"<", lessym}, {"<=", leqsym},
    {">", gtrsym}, {">=", geqsym}
};

struct Lexeme symbolTable[] = {
    {"(", lparentsym}, {")", rparentsym},{",", commasym}, {";", semicolonsym}, {".", periodsym}, {":=", becomessym}
};

int COMMENT_FLAG = 0; // Marks for comments and multilined comments

void addToTokenList(struct Lexeme lexemearray[], int* tokenCount, TokenType type, const char* value) {
    lexemearray[*tokenCount].Token = type;
    strncpy(lexemearray[*tokenCount].Lexeme, value, sizeof(lexemearray[*tokenCount].Lexeme) - 1);
    lexemearray[*tokenCount].Lexeme[sizeof(lexemearray[*tokenCount].Lexeme) - 1] = '\0'; // Ensure null-termination
    (*tokenCount)++;
    return;
}
int walker = 0;

int find_comment_end(FILE* fp, char* buffer, int* line_pos, int buffer_len, long saved_pos) {
    int i = *line_pos;
    //char original_buffer[60]; 
    //strcpy(original_buffer, buffer);
    while (1) {
        while (i < buffer_len) {
            if (buffer[i] == '*' && buffer[i + 1] == '/') {
                *line_pos = i + 2;
                return 1; // Found end of comment
            }
            i++;
        }
        // Read next line if not found
        if (fgets(buffer, 60, fp) == NULL) {
            break;
        }
        buffer_len = strlen(buffer);
        i = 0;
    }
    //strcpy(buffer, original_buffer); // Restore the original buffer content
    //*line_pos = i;
    fseek(fp, saved_pos+2, SEEK_SET); // Restore file position
    fgets(buffer, 60, fp); // Re-read the original line
    return 0;
}

void parser(char* line, struct Lexeme* token_List, FILE* fp) {
    char c;
    // Reads through each character. Will need logic to address spaces, newlines, and return carraige. and to identify when it runs into a different type of token

    char token[30];


    // Flag to identify which possibilites are left per check of a token. Will be used to identify what is possible for proper error checking
    int Identifier_flag = 0;
    int Keyword_flag = 0;
    int OP_flag = 0;
    int Punct_flag = 0;
    int Constant_flag = 0;


    // Length Limit
    int identifier_character_count = 0; // Identifiter names should not go past 11 characters
    int constant_check = 0; // Numbers should not go past 5 digits
    TokenType s;
    int i = 0, j = 0; // Will be used with the token array.

    int len = strlen(line);
    // Scans through the line character by character
    while (i < len) {
        // Check for start of comment
        if (line[i] == '/' && line[i + 1] == '*') {
            // Look ahead for closing "*/"
            long saved_pos = ftell(fp);

            if (saved_pos == -1L) {
                perror("ftell failed");
                exit(EXIT_FAILURE);
            }

            int comment_closed = find_comment_end(fp, line, &i, len, saved_pos);
            if (comment_closed) {
                // Skip everything between "/*" and "*/"
                continue;
            }
            else {
                // Treat '/' and '*' as separate tokens
                token[0] = '/'; token[1] = '\0';
                printf("%-8.8s %d\n", token, slashsym);
                addToTokenList(token_List, &walker, slashsym, token);

                token[0] = '*'; token[1] = '\0';
                printf("%-8.8s %d\n", token, multsym);
                addToTokenList(token_List, &walker, multsym, token);
                //i = saved_pos;
                fseek(fp, saved_pos, SEEK_SET);

                i += 2;
                continue;
            }

        }

        char character = line[i];
        if (((line[i] >= 'a' && line[i] <= 'z') || (line[i] >= 'A' && line[i] <= 'Z')) && COMMENT_FLAG == 0) {
            char character = line[i];
            // Need to check if the previous was a number to seperate the tokens and flush the token array
            if (line[i - 1] >= '0' && line[i - 1] <= '9') {
                s = numbersym;
                printf("%-8.8s %d\n", token, numbersym);
                j = 0;
                token[j] = '\0';
                constant_check = 0;


            }

            token[j] = character;
            token[j + 1] = '\0';
            i++, j++;
            Identifier_flag = 1;
            identifier_character_count++; // Should not go past 11 characters
            if (token[0] != '\0' && i == len) {
                if (identifier_character_count < 11) {
                    s = identsym;
                    printf("%-8.8s %d\n", token, identsym);
                    addToTokenList(token_List, &walker, s, token);
                }
                else {
                    printf("%-8.8s identifier too long\n", token);
                    addToTokenList(token_List, &walker, skipsym, token);
                }
            }
        }

        // Symbols Marks the end of a token and the start of a new one
        else if ((line[i] == ',' || line[i] == ' ' || line[i] == ';' || line[i] == '\n' || (line[i] == ':' && line[i + 1] == '=') || line[i] == '.' || line[i] == '<' && line[i + 1] == '=' || line[i] == '>' && line[i + 1] == '=') && COMMENT_FLAG == 0) {


            // Start of symbol token, print the current token status and flush the token array.
            char character = line[i];

            // If the next symbol is an assignment operator
            if (line[i] == ':' && line[i + 1] == '=') {
                token[j] = ':';
                token[j + 1] = '=';
                token[j + 2] = '\0';
                i += 2;
                //printf("%-8.8s %d\n", token, becomessym);
                //addToTokenList(token_List, &walker, becomessym, token);

            }
            else if (line[i] == '>' && line[i + 1] == '=') {
                token[j] = '>';
                token[j + 1] = '=';
                token[j + 2] = '\0';
                i += 2;
                printf("%-8.8s %d\n", token, geqsym);
                addToTokenList(token_List, &walker, geqsym, token);

            }
            else if (line[i] == '<' && line[i + 1] == '=') {
                token[j] = '<';
                token[j + 1] = '=';
                token[j + 2] = '\0';
                i += 2;
                printf("%-8.8s %d\n", token, leqsym);
                addToTokenList(token_List, &walker, leqsym, token);
            }
            else if (line[i] == '<' && line[i + 1] == '>') {
                token[j] = '<';
                token[j + 1] = '>';
                token[j + 2] = '\0';
                i += 2;
                printf("%-8.8s %d\n", token, neqsym);
                addToTokenList(token_List, &walker, neqsym, token);

            }

            // Check to see what symbol
            for (int k = 0; k < 6; k++) {
                if (strcmp(token, symbolTable[k].Lexeme) == 0) {
                    //If successful a keyword has been hit and we break at the end and we find out which keyword has been hit.
                    s = symbolTable[k].Token;
                    printf("%-8.8s %d\n", symbolTable[k].Lexeme, symbolTable[k].Token);
                    addToTokenList(token_List, &walker, s, token);
                    Punct_flag = 1;
                    Identifier_flag = 0;
                    break;
                }
            }


            for (int k = 0; k < 15; k++) {
                if (strcmp(token, keywordTable[k].Lexeme) == 0) {
                    //If successful a keyword has been hit and we break at the end and we find out which keyword has been hit.
                    printf("%-8.8s %d\n", keywordTable[k].Lexeme, keywordTable[k].Token);
                    s = keywordTable[k].Token;
                    addToTokenList(token_List, &walker, s, token);
                    Keyword_flag = 1;
                    Identifier_flag = 0;
                    break;
                }
            }


            if (Identifier_flag == 1 && identifier_character_count < 11) {
                s = identsym;
                printf("%-8.8s %d\n", token, identsym);
                addToTokenList(token_List, &walker, s, token);
            }
            else if (Identifier_flag == 1) {
                s = skipsym;
                printf("%-8.8s Identifier too long\n", token);
                addToTokenList(token_List, &walker, s, token);
            }
            if (Constant_flag == 1 && constant_check < 6) {
                s = numbersym;
                printf("%-8.8s %d\n", token, numbersym);
                addToTokenList(token_List, &walker, s, token);
            }
            else if (Constant_flag == 1) {
                s = skipsym;
                printf("%-8.8s Number too long\n", token);
                addToTokenList(token_List, &walker, s, token);

            }

            j = 0;
            token[j] = line[i];
            token[j + 1] = '\0'; // Strcmp would not work properly without this at the end for comparing.



            // Check to see what symbol
            for (int k = 0; k < 6; k++) {
                if (strcmp(token, symbolTable[k].Lexeme) == 0) {
                    //If successful a keyword has been hit and we break at the end and we find out which keyword has been hit.
                    s = symbolTable[k].Token;
                    printf("%-8.8s %d\n", symbolTable[k].Lexeme, symbolTable[k].Token);
                    Punct_flag = 1;
                    Identifier_flag = 0;
                    addToTokenList(token_List, &walker, s, token);
                    break;
                }
            }



            // End of token. Count resets to 0 identifier and constant
            Identifier_flag = 0;
            Keyword_flag = 0;
            Punct_flag = 0;
            Constant_flag = 0;

            identifier_character_count = 0;
            constant_check = 0;

            token[0] = '\0';
            i++;
            j = 0;

            continue;
        }
        else if ((line[i] == '+' || line[i] == '-' || line[i] == '*' || line[i] == '/' || line[i] == '<' || line[i] == '>' || line[i] == '<' && line[i + 1] == '=' || line[i] == '>' && line[i + 1] == '=') || COMMENT_FLAG == 1) {

            // Operation to handle comments
            if ((line[i] == '/' && line[i + 1] == '*' && COMMENT_FLAG == 0) || COMMENT_FLAG == 1) {
                COMMENT_FLAG = 1;
                if (line[i] == '*' && line[i + 1] == '/') {
                    COMMENT_FLAG = 0; // Marks the end of the comment line
                    i++;
                }
                i++;
                continue;
            }
            else if (line[i] == '>' && line[i + 1] == '=') {
                token[j] = '>';
                token[j + 1] = '=';
                token[j + 2] = '\0';
                i += 2;
                printf("%-8.8s %d\n", token, geqsym);
                addToTokenList(token_List, &walker, geqsym, token);

            }
            else if (line[i] == '<' && line[i + 1] == '=') {
                token[j] = '<';
                token[j + 1] = '=';
                token[j + 2] = '\0';
                i += 2;
                printf("%-8.8s %d\n", token, leqsym);
                addToTokenList(token_List, &walker, leqsym, token);
            }
            else if (line[i] == '<' && line[i + 1] == '>') {
                token[j] = '<';
                token[j + 1] = '>';
                token[j + 2] = '\0';
                i += 2;
                printf("%-8.8s %d\n", token, neqsym);
                addToTokenList(token_List, &walker, neqsym, token);

            }

            // Start of operator token, print the current token status and flush the token array.
            j = 0;

            if (Identifier_flag == 1) {
                s = identsym;
                printf("%-8.8s %d\n", token, identsym);
                addToTokenList(token_List, &walker, s, token);
            }
            else if (Identifier_flag == 1 && identifier_character_count > 11) {
                s = skipsym;
                printf("%-8.8s Identifier too long\n", token);
                addToTokenList(token_List, &walker, s, token);
            }
            if (Constant_flag == 1 && constant_check < 6) {
                s = numbersym;
                printf("%-8.8s %d\n", token, numbersym);
                addToTokenList(token_List, &walker, s, token);
            }
            else if (Constant_flag == 1) {
                s = skipsym;
                printf("'%-8.8s' Number too long\n", token);
                addToTokenList(token_List, &walker, s, token);

            }


            token[j] = line[i];
            token[j + 1] = '\0'; // Strcmp would not work if we did not add this at the end.


            for (int k = 0; k < 10; k++) {
                if (strcmp(token, operatorTable[k].Lexeme) == 0) {
                    //If successful a operator has been hit and we break at the end and we find out which keyword has been hit.
                    s = operatorTable[k].Token;
                    printf("%-8.8s %d\n", operatorTable[k].Lexeme, operatorTable[k].Token);
                    addToTokenList(token_List, &walker, s, token);
                    break;
                }
            }

            // End of token. Count resets to 0 identifier and constant
            Identifier_flag = 0;
            Keyword_flag = 0;
            Punct_flag = 0;
            Constant_flag = 0;

            identifier_character_count = 0;
            constant_check = 0;
            token[0] = '\0';
            i++;
            j = 0;
        }

        else if ((line[i] >= '0' && line[i] <= '9') && constant_check < 6) {
            constant_check++;
            Constant_flag = 1;
            token[j] = line[i];
            token[j + 1] = '\0';
            i++, j++;
            if (token[0] != '\0' && i == len) {
                if (constant_check < 6) {
                    s = numbersym;
                    printf("%-8.8s %d\n", token, numbersym);
                    addToTokenList(token_List, &walker, s, token);
                }
                else {
                    printf("%-8.8s number too long\n", token);
                    addToTokenList(token_List, &walker, skipsym, token);
                }
            }
        }


        // If its not a symbol, identifier/keyword, operator, then its a constant
        else {
            // Invalid Symbol Found
            // If the token has not been cleaned before the invalid symbol print the token and flush the token array
            // Keyword and Identifier are mutually exclusive. If one is true the other is false
            for (int k = 0; k < 15; k++) {
                if (strcmp(token, keywordTable[k].Lexeme) == 0) {
                    //If successful a keyword has been hit and we break at the end and we find out which keyword has been hit.
                    s = keywordTable[k].Token;
                    printf("%-8.8s %d\n", keywordTable[k].Lexeme, keywordTable[k].Token);
                    addToTokenList(token_List, &walker, s, token);
                    Keyword_flag = 1;
                    Identifier_flag = 0;
                    break;
                }
            }

            if (Identifier_flag == 1 && identifier_character_count < 11) {
                printf("%-8.8s %d\n", token, identsym);
                addToTokenList(token_List, &walker, identsym, token);
            }
            else if (Identifier_flag == 1) {
                s = skipsym;
                printf("%-8.8s Identifier too long\n", token);
                addToTokenList(token_List, &walker, s, token);
            }
            if (Constant_flag == 1 && constant_check < 6) {

                printf("%-8.8s %d\n", token, numbersym);
                addToTokenList(token_List, &walker, numbersym, token);
            }
            else if (Constant_flag == 1) {
                printf("%-8.8s Number too long\n", token);
                addToTokenList(token_List, &walker, skipsym, token);

            }
            j = 0;
            token[j] = line[i];
            token[j + 1] = '\0'; // Strcmp would not work properly without this at the end for comparing.
            printf("%-8.8s Invalid symbol\n", token);
            addToTokenList(token_List, &walker, skipsym, token);
            i++;
            j = 0;
            // End of token. Count resets to 0 identifier and constant
            Identifier_flag = 0;
            Keyword_flag = 0;
            Punct_flag = 0;
            Constant_flag = 0;
            identifier_character_count = 0;
            constant_check = 0;
            token[0] = '\0';
            continue;
        }





    }
}

// Add this function to print the token list after parsing
void printTokenList(struct Lexeme* token_List, int count) {
    printf("\nToken List:\n\n");
    for (int i = 0; i < count; i++) {
        // Print token type
        printf("%d ", token_List[i].Token);
        // For identifiers and numbers, also print the lexeme
        if (token_List[i].Token == identsym || token_List[i].Token == numbersym) {
            printf("%s ", token_List[i].Lexeme);
            // Add what identifier is it
        }
    }
    printf("\n");
}

int main(int argc, char* argv[])
{

    // Opens the file
    FILE* fp = fopen("input2.txt", "r");

    // Stops if it could not find it
    if (fp == NULL) {
        printf("File could not be found\n");
        exit(0);
    }
    char line[500];

    printf("Source Program:\n\n");
    while (fgets(line, 500, fp) != NULL) {
        printf(line);
    }
    rewind(fp);

    printf("\n\nLexeme Table:\n\n");


    printf("lexeme   token type\n");

    struct Lexeme lexemearray[500]; // Array to hold the tokens and lexemes

    // This is probably the dummest way we can do what i am thinking of in my head.
    while ((fgets(line, sizeof(line), fp) != NULL)) {
        parser(line, lexemearray, fp);
    }


    printTokenList(lexemearray, walker);

    return 0;
}

