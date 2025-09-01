#include "RPN.hpp"
#include <stdexcept>

RPN::RPN(){}

RPN::RPN(RPN& other)
{
    expression = other.expression;
}

RPN& RPN::operator=(RPN& other)
{
    if (this != &other)
    {
        expression = other.expression;
    }
    return *this;
}

RPN::~RPN(){}

int RPN::solveExpression(std::string input)
{
    int result = 0;
    int a;
    int b;

    for (size_t i = 0; i < input.size(); i++)
    {
       
        if (!isdigit(input[i]) && input[i] != ' ' && std::string("+-*/").find(input[i]) == std::string::npos)
            throw std::invalid_argument("Error");

        if (isdigit(input[i]) && i > 0 && isdigit(input[i-1]))
            throw std::invalid_argument("Error");

        if (isdigit(input[i]))
            expression.push(input[i] - 48);
        else if (input[i] != ' ')
        {
            if (expression.size() < 2)
                throw std::invalid_argument("Error");

            b = expression.top();
            expression.pop();
            
            a = expression.top();
            expression.pop();

            switch(input[i])
            {
                case '+': result = a + b;
                    break ;
                case '-': result = a - b;
                    break;
                case '*': result = a * b;
                    break;
                case '/': 
                    if (b == 0) 
                        throw std::invalid_argument("Error");
                    result = a / b; 
                    break;
    
            }
            expression.push(result);  
        }
    }

    if (expression.size() != 1)
        throw std::invalid_argument("Error");

    return expression.top();
}