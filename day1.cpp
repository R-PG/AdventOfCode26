#include <iostream>
#include <string>
#include <sstream>
#include <unordered_map>
#include <algorithm>

std::string line;
std::unordered_map<int,int> counts;

int main()
{
    while(std::getline(std::cin, line))
    {
        int id;
        std::istringstream iss(line);
        iss >> id;
        counts[id]++;
    }

    int result{1};

    for (int i{0}; i < 3; ++i)
    {
        auto elem = std::ranges::max_element(counts, std::ranges::less{}, &std::unordered_map<int,int>::value_type::second);
        result *= elem->first;
        counts.erase(elem);
    }
    std::cout << result << std::endl;
}