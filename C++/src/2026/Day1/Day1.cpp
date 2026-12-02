#include "Day1.h"

#include <map>
#include <vector>
#include <algorithm>
#include <iostream>

AoCSolution_2026_1::AoCSolution_2026_1()
: AoCDaySolution({"2026", "1"})
{
}

std::string AoCSolution_2026_1::PartOne()
{
    std::map<std::string, int> numbers;

    for(auto id : m_input)
    {
        if(numbers.count(id) == 0)
        {
            numbers[id] = 0;
        }

        numbers[id] += 1;
    }

    std::vector<std::pair<std::string, int>> sorted(numbers.begin(), numbers.end());
    std::ranges::sort(sorted, std::greater{}, &std::pair<std::string, int>::second);

    size_t product = std::stoi(sorted[0].first) * std::stoi(sorted[1].first) * std::stoi(sorted[2].first);

    return std::to_string(product);
}

std::string AoCSolution_2026_1::PartTwo()
{
    std::map<std::string, int> numbers;

    for(auto id : m_input)
    {
        if(numbers.count(id) == 0)
        {
            numbers[id] = 0;
        }

        numbers[id] += 1;
    }

    std::vector<std::pair<std::string, int>> sorted(numbers.begin(), numbers.end());
    std::ranges::sort(sorted, std::less{}, &std::pair<std::string, int>::second);

    size_t product = std::stoi(sorted[0].first) * std::stoi(sorted[1].first) * std::stoi(sorted[2].first);
    return std::to_string(product);
}

AOC_REGISTER(2026, 1, AoCSolution_2026_1);
