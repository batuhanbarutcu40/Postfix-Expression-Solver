#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STACK 200 // maximum size of the stack used when evaluating the postfix expression

typedef enum
{
    TYPE_NUMBER,   // digits (0-9)
    TYPE_OPERATOR, // operators (+, -, *, /, ^)
    TYPE_VARIABLE  // variables (a, b, c...)
} TokenType;       // token types

typedef struct
{
    TokenType type;    // token type
    int number;        // the value of the number token
    char operator;     // the operator symbol (+, -, , /, ^)
    char variableName; // the unknown variable name (a, b, c...)

    // trial values assigned for the unknowns
    int isAssignedOperator; // 1: trying as operator, 0: trying as number
    char assignedOperator;  // trying operator
    int assignedNumber;     // trying number
} Token;                    // structure of a token

Token tokens[200];       // array containing the tokens given in the postfix expression (maximum 200 tokens)
int token_count = 0;     // number of tokens in the expression
int unknown_indices[25]; // indices of unknown tokens in the tokens array
int unknown_count = 0;   // number of unknowns

int target_result = 0; // target result after the '=' in the postfix expression

int ipow(int base, int exp) // power function that returns an integer value
{
    int res = 1;
    for (int i = 0; i < exp; i++)
    {
        res *= base;
    }
    return res;
}

// check if the postfix expression can be evaluated, and if so, assign the result to '*result'
int evaluate(int *result)
{
    int stack[MAX_STACK]; // stack for evaluating the postfix expression
    int top = -1;         // top index of the stack

    for (int i = 0; i < token_count; i++) // traverse all tokens
    {
        Token currentToken = tokens[i]; // assign the current token to a temporary token variable

        int isNumber = 0;         // variable to check if the current token is a number
        int currentNumber = 0;    // variable to hold the value if the current token is a number
        char currentOperator = 0; // variable to hold the operator if the current token is an operator

        // determine the type of the current token
        if (currentToken.type == TYPE_VARIABLE) // if the current token is a variable. 2 possibilities: assigned as operator or number
        {
            if (currentToken.isAssignedOperator) // assigned as operator
            {
                currentOperator = currentToken.assignedOperator; // assign the current token's operator to a temporary variable
            }
            else // assigned as number
            {
                isNumber = 1;                                // mark as number
                currentNumber = currentToken.assignedNumber; // assign the current token's number to a temporary variable
            }
        }
        else if (currentToken.type == TYPE_NUMBER) // if the current token is a number
        {
            isNumber = 1;                        // mark as number
            currentNumber = currentToken.number; // assign the current token's number to a temporary variable
        }
        else if (currentToken.type == TYPE_OPERATOR) // if the current token is an operator
        {
            currentOperator = currentToken.operator; // assign the current token's operator to a temporary variable
        }

        // process the current token based on its type
        if (isNumber) // if the current token is a number
        {
            if (top < MAX_STACK - 1) // check for stack overflow
            {                               
                top++;                      // increment the top index because we are adding a new element
                stack[top] = currentNumber; // push the number onto the stack
            }
            else
            {
                return 0; // stack overflow error
            }
        }
        else // if the current token is an operator
        {
            if (top >= 1) // check if there are at least two numbers on the stack to perform the operation
            { 
                // the stack currently has exactly the order: "a -> b -> operator" so we need to pop b first, then a.
                int b = stack[top]; // pop the number from the top of the stack
                top--;              // decrement the top index
                int a = stack[top]; // pop the next number from the top of the stack
                int res = 0;        // variable to hold the result of the operation

                switch (currentOperator) // perform the operation based on the operator
                {
                case '+':
                    res = a + b;
                    break;
                case '-':
                    res = a - b;
                    break;
                case '*':
                    res = a * b;
                    break;
                case '/':
                    if (b != 0 && a % b == 0) // check for division by zero and exact division
                    { 
                        res = a / b;
                        break;
                    }
                    else
                    {
                        return 0; // division by zero or non-integer division error
                    }
                case '^':
                    if (b >= 0) // check for negative exponent
                    { 
                        res = ipow(a, b);
                        break;
                    }
                    else
                    {
                        return 0; // negative exponent error
                    }
                default: // invalid operator
                    return 0;
                }
                stack[top] = res; // push the result back onto the stack
            }
            else
            {
                return 0; // not enough operands error
            }
        }
    }

    if (top == 0) // if there is exactly one element left on the stack, the evaluation is successful
    {                       
        *result = stack[0]; // assign the result to the output parameter
        return 1;           // evaluation successful
    }
    else
    {
        return 0;
    }
}

// recursive function to try all combinations of operators and numbers for the unknowns
void solve(int unknown_index)
{
    if (unknown_index == unknown_count) // if all unknowns have been assigned
    {
        int final_res = 0;        // variable to hold the final result of the postfix expression evaluation
        if (evaluate(&final_res)) // evaluate the postfix expression with the current assignments
        {
            if (final_res == target_result) // Does the result of the postfix expression, after variable assignments, equal the target result?
            {
                printf("(");
                for (int i = 0; i < unknown_count; i++) // print the current combination of unknowns
                {
                    if (tokens[unknown_indices[i]].isAssignedOperator) // assigned as operator
                    {                                                              
                        printf("%c", tokens[unknown_indices[i]].assignedOperator); // print operator
                    }
                    else // assigned as number
                    {                                                            
                        printf("%d", tokens[unknown_indices[i]].assignedNumber); // print number
                    }
                    if (i < unknown_count - 1) // add a comma after the unknown if it is not the last one
                    { 
                        printf(",");
                    }
                }
                printf(")\n"); // print newline after the combination
            }
        }
        return; // return to the previous point (back to the solve call within the operator/number trial)
    }

    // recursive case: try assigning an operator or a number to the current unknown

    // first option: try as operator
    tokens[unknown_indices[unknown_index]].isAssignedOperator = 1; // mark as operator
    char ops[] = {'+', '-', '*', '/', '^'};                        // array of possible operators
    for (int i = 0; i < 5; i++)
    {
        tokens[unknown_indices[unknown_index]].assignedOperator = ops[i]; // try each operator in order
        solve(unknown_index + 1);                                         // a value has been assigned to this unknown, move on to the next unknown
    }

    // second option: try as number ( 1 to 100 )
    tokens[unknown_indices[unknown_index]].isAssignedOperator = 0; // mark as number
    for (int i = 1; i <= 100; i++)
    {
        tokens[unknown_indices[unknown_index]].assignedNumber = i; // try numbers sequentially from 1 to 100
        solve(unknown_index + 1);                                  // a value has been assigned to this unknown, move on to the next unknown
    }
}

// function to parse the input postfix expression
void parsing(char *input)
{
    char *ptr = strtok(input, " "); // split the input expression by spaces and get the first token
    while (ptr != NULL)             // iterate through each token one by one (until the token is null)
    {
        if (!strcmp(ptr, "=")) // if the current token is '='
        {
            ptr = strtok(NULL, " ");   // get the next token after '='
            target_result = atoi(ptr); // assign the entire expression after '=' to the target result
            break;                     // exit the loop as we have reached the end of the expression
        }

        // is the current token a number?
        if (isdigit(ptr[0])) // check if the first character of the token is a digit
        {
            tokens[token_count].type = TYPE_NUMBER; // mark as number
            tokens[token_count].number = atoi(ptr); // convert the string token to an integer and assign it
        }
        // is the current token an operator?
        else if (strchr("+-*/^", ptr[0])) // check if the token is one of the operators
        {
            tokens[token_count].type = TYPE_OPERATOR; // mark as operator
            tokens[token_count].operator = ptr[0];    // assign the operator symbol
        }
        // is the current token a unknown?
        else
        {
            tokens[token_count].type = TYPE_VARIABLE;     // mark as variable
            tokens[token_count].variableName = ptr[0];    // assign the variable name
            unknown_indices[unknown_count] = token_count; // store the index of this unknown token
            unknown_count++;                              // increment the count of unknowns
        }

        token_count++;           // increment the token count
        ptr = strtok(NULL, " "); // get the next token
    }
}

int main()
{
    char input[500]; // char array for the postfix expression
    printf("Enter the postfix expression:\n");
    fgets(input, 500, stdin); // read the postfix expression from standard input
    parsing(input);           // parse the input expression
    printf("Possible number combinations for ( ");
    for (int i = 0; i < unknown_count; i++)
    {
        printf("%c ", tokens[unknown_indices[i]].variableName); // print the variable names of the unknowns
    }
    printf(")\n");
    solve(0); // Find all combinations of the unknowns from index 0 to the last index using recursion.

    return 0;
}