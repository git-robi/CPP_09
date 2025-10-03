#pragma once
#include <stack>
#include <iostream>

class RPN
{
    private:
        
        std::stack<int> expression;

    public:
        
        RPN();
        RPN(RPN& other);
        RPN &operator=(RPN& other);
        ~RPN();

        int solveExpression(std::string input);

};
