/*

Programmingn Languages Homework 2
9/8/2025

Question 2:
Write a program to evaluate a prefix integer expression only with positive
integers. That is no negative numbers. The operations allowed are +, - , *
and /.
Sample input Sample output
+ 2 3 5
* 2 + 3 4 14
* + 20 30 40 2000
- 2 + 3 / 4 16 -1
Note spaces are the delimiters.
NO STACKS, NO ARRAYS. Only use recursion. You will understand
why we don’t have negative numbers later. (You need to look ahead).

Derek Tsang
September 5, 2025
*/

#include <iostream>
#include <cstring>


char expr[100];
int id = 0;

/*
Defining a grammar

G(N,R,T,S)
N = {expr, op, int}
R =
    expr -> op expr expr
    expr -> int
    op -> + | - | * | /
    int -> 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9

T = {+, -, *, /, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9}
S = expr
*/
int parseInt()
{

    int num = 0;
    while (expr[id] >= '0' && expr[id] <= '9')
    {
        num = num * 10 + (expr[id] - '0');
        ++id;
    }
    return num;
}

void skipSpaces()
{
    while (expr[id] == ' ')
    {
        ++id;
    }
}

int eval()
{
    skipSpaces();
    char token = expr[id];
    id++;
    if (token >= '0' && token <= '9')
    {
        id--;
        return parseInt();
    }
    else
    {
        int left = eval();
        int right = eval();

        switch (token)
        {
        case '+':
            return left + right;
        case '-':
            return left - right;
        case '*':
            return left * right;
        case '/':
            return left / right;
        default:
            return 0;
        }
    }
}

int main(){
    while(true){

        std::cout << "INPUT: " << std::flush;
        std::cin.getline(expr, 100);

        if (strcmp(expr, "quit") == 0)
            break;
        int result = eval();

        std::cout << "EXPRESSION: " << expr << std::endl;
        std::cout << "RESULT: " << result << std::endl << std::flush;

        // reset
        id = 0;
        std::memset(expr, 0, sizeof expr);
    }
    return 0;
}


