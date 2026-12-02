#include "Utility.h"

#include <chrono>
#include <fstream>
#include <iostream>
#include <sstream>

#ifndef AOC_RESOURCE_DIR
#define AOC_RESOURCE_DIR "Resources"
#endif

namespace aoc
{
    std::vector<Registration>& Registry()
    {
        static std::vector<Registration> registry;
        return registry;
    }

    Registrar::Registrar(int year, int day, Factory create)
    {
        Registry().push_back({year, day, create});
    }

    std::filesystem::path ResourceRoot()
    {
        if (const char* env = std::getenv("AOC_RESOURCE_DIR"))
        {
            return env;
        }
        return AOC_RESOURCE_DIR;
    }
}

AoCDaySolution::AoCDaySolution(InputDate&& date)
:
m_date(date)
{
}

std::filesystem::path AoCDaySolution::ResourceDir() const
{
    return aoc::ResourceRoot() / m_date.year / (std::string("day_") + m_date.day);
}

bool AoCDaySolution::Solve()
{
    return Solve(ResourceDir() / "input.txt");
}

bool AoCDaySolution::Solve(const std::filesystem::path& inputFile)
{
    if (!readData(inputFile))
    {
        return false;
    }
    printResult();
    return true;
}

namespace
{
    template <typename Fn>
    std::string timed(Fn&& fn, double& outMs)
    {
        const auto start = std::chrono::steady_clock::now();
        std::string result = fn();
        const auto end = std::chrono::steady_clock::now();
        outMs = std::chrono::duration<double, std::milli>(end - start).count();
        return result;
    }
}

void AoCDaySolution::printResult()
{
    std::cout << "=============================== " << m_date.year << " day " << m_date.day
              << " ===============================\n";

    double ms = 0.0;
    std::string result = timed([this] { return PartOne(); }, ms);
    std::cout << "Part1 (" << ms << " ms):\n" << result << "\n";

    result = timed([this] { return PartTwo(); }, ms);
    std::cout << "Part2 (" << ms << " ms):\n" << result << "\n";

    std::cout << "==========================================================================\n";
}

bool AoCDaySolution::readData(const std::filesystem::path& inputFile)
{
    std::ifstream ifs(inputFile, std::ios::binary);
    if (!ifs)
    {
        std::cerr << "Could not open input file: " << inputFile.string() << "\n"
                  << "Fetch it with: ./scripts/fetch_input.sh " << m_date.year << " " << m_date.day << "\n";
        return false;
    }

    std::stringstream sstream;
    sstream << ifs.rdbuf();
    m_rawInput = sstream.str();

    // Normalise Windows line endings so solutions only ever see '\n'.
    std::erase(m_rawInput, '\r');

    m_input.clear();
    std::istringstream lines(m_rawInput);
    std::string line;
    while (std::getline(lines, line, '\n'))
    {
        m_input.emplace_back(line);
    }
    return true;
}
