#pragma once
#include <string>
#include <map>

// read the input file, put the values in a map 
class BitcoinExchange
{
    private:
        std::map<std::string, float> database;
    
    public:
        BitcoinExchange();
        ~BitcoinExchange();
        BitcoinExchange(const BitcoinExchange& other);
        BitcoinExchange& operator=(const BitcoinExchange& other);

        void parseDB(std::string db);
        bool isLineValid(std::string line);
        void printValue(std::string date, float rate, float value);
        void findValue(std::string line);
        void processInput(std::string input);

};