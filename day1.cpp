#include <iostream>
#include <string>
#include <sstream>
#include <unordered_map>
#include <algorithm>
#include <vector>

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

    std::vector<std::pair<int,int>> counts_vector(counts.begin(), counts.end());

    std::ranges::sort(counts_vector, std::ranges::greater{}, &std::pair<int,int>::second);

    std::cout << counts_vector[0].first * counts_vector[1].first * counts_vector[2].first << std::endl;
}