#ifndef UTILITIES_HPP
#define UTILITIES_HPP

#include "typedefs.hpp"
#include <iostream>
#include <iomanip>
#include <fstream>

template <typename T, typename U>
std::ostream& operator<<(std::ostream& os, const std::unordered_map<T,U>& m)
{
    os << "{ ";
    for (auto& [k,v] : m)
    {
        os << '{' << k << ',' << v << "} ";
    }
    os << " }\n";
    return os;
}

template <typename T>
std::ostream& operator<<(std::ostream& os, const std::vector<T>& v)
{
    for (auto& e : v)
    {
        os << '[' << e << "] ";
    }
    return os;
}

void readIntFromFile(const std::string& fname, std::vector<int>& vi)
{
    std::ifstream f(fname);
    if (!f.is_open())
    {
        std::cerr << "Error opening " << fname << ". Exiting.\n";
        return;
    }

    std::string str;
    while (getline(f, str))
    {
        try
        {
            int id = stoi(str);
            vi.emplace_back(id);
        }
        catch (const std::invalid_argument& e)
        {
            std::cerr << "Invalid input: " << e.what();
            std::cerr << "\nInput: "  << str << '\n';
        }
        catch (const std::out_of_range& e)
        {
            std::cerr << "Out of range: " << e.what();
            std::cerr << "\nInput: "  << str << '\n';
        }
    }
    f.close();
}

#endif // UTILITIES_HPP
