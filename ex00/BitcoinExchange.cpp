#include "BitcoinExchange.hpp"
#include <fstream>
#include <iostream>
#include <cstdlib>

BitcoinExchange::BitcoinExchange()
{
}

BitcoinExchange::~BitcoinExchange()
{
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange& other)
{
    database = other.database;
}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& other)
{
    if (this != &other)
    {
        database = other.database;
    }
    return *this;
}

void BitcoinExchange::parseDB(std::string db)
{
    std::string line;
    std::string date;
    float rate;

    std::ifstream file(db.c_str());

    while (getline(file, line))
    {
        if (line != "date,exchange_rate")
        {
            date = line.substr(0, line.find(","));
            rate = atof(line.substr(line.find(",") + 1).c_str());
            database[date] = rate;
        }
    }
    file.close();
}


bool BitcoinExchange::isLineValid(std::string line)
{
    std::string date;
    float value;

    if (line.find(" | ") == std::string::npos)
    {
        std::cout << "Error: bad input => " << line << std::endl;
        return false;
    }

    date = line.substr(0, line.find(" | "));
    
    std::string valueStr = line.substr(line.find(" | ") + 3);

    if (date.empty() || valueStr.empty())
    {
        std::cout << "Error: bad input => " << line << std::endl;
        return false;
    }
    
    //date validation
    if (date.length() != 10 || date[4] != '-' || date[7] != '-')
    {
        std::cout << "Error: bad input => " << line << std::endl;
        return false;
    }
    for (size_t i = 0; i < date.size(); i++)
    {
        if (i != 4 && i != 7 && !isdigit(date[i]))
        {
            std::cout << "Error: bad input => " << line << std::endl;
            return false;
        }

    }

    //value validation
    if (valueStr.length() > 10 || (valueStr.length() == 10 && valueStr > "2147483647"))
    {
        std::cout << "Error: too large a number." << std::endl;
        return false;
    }

    char* endptr;
    value = strtof(valueStr.c_str(), &endptr);

    if (*endptr != '\0')
    {
        std::cout << "Error: bad input => " << line << std::endl;
        return false;
    }
    if (value < 0)
    {
        std::cout << "Error: not a positive number." << std::endl;
        return false;
    }
    return true;
}

void BitcoinExchange::printValue(std::string date, float rate, float value)
{
    std::cout << date << " => " << value << " = " << rate * value << std::endl;
}

void BitcoinExchange::findValue(std::string line)
{
    std::string date = line.substr(0, line.find(" | "));
    float value = atof(line.substr(line.find(" | ") + 3).c_str());

    //here I check if it's a direct match
    std::map<std::string, float>::iterator it = database.find(date);
    if (it != database.end())
    {
        printValue(it->first, it->second, value);
        return ;
    }

    //if not I look for the closest previous date
    it = database.upper_bound(date);
    if (it != database.begin())
    {
        --it;
        printValue(it->first, it->second, value);
    }
    else
        std::cout << "Error: no data available for date " << date << std::endl;

}
void BitcoinExchange::processInput(std::string input)
{
    std::string line;
    std::fstream file(input.c_str());
    
    getline(file, line);
    if (line != "date | value")
    {
        std::cout << "Error: bad input => " << line << std::endl;
        file.close();
        return ; //do I return or continue ???????
    }
    while (getline(file, line))
    {
        if (isLineValid(line))
            findValue(line);
    }

    file.close();
}

