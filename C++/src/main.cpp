#include "Utility.h"

#include <algorithm>
#include <charconv>
#include <iostream>
#include <optional>
#include <sstream>
#include <string_view>

namespace
{
    void printUsage()
    {
        std::cout <<
            "Usage: aoc [[year] day] [options]\n"
            "\n"
            "  aoc                 Run the most recent registered solution\n"
            "  aoc <day>           Run <day> of the most recent year\n"
            "  aoc <year> <day>    Run a specific day\n"
            "\n"
            "Options:\n"
            "  -e, --example       Use example.txt instead of input.txt\n"
            "  -eN                 Use exampleN.txt (e.g. -e2 for example2.txt)\n"
            "  -i, --input FILE    Use FILE as input\n"
            "  -l, --list          List registered solutions\n"
            "  -h, --help          Show this help\n";
    }

    std::optional<int> parseInt(std::string_view s)
    {
        int value = 0;
        auto [ptr, ec] = std::from_chars(s.data(), s.data() + s.size(), value);
        if (ec != std::errc() || ptr != s.data() + s.size())
        {
            return std::nullopt;
        }
        return value;
    }
}

int main(int argc, char** argv)
{
    auto registry = aoc::Registry();
    std::sort(registry.begin(), registry.end(), [](const auto& a, const auto& b) {
        return a.year != b.year ? a.year < b.year : a.day < b.day;
    });

    if (registry.empty())
    {
        std::cerr << "No solutions registered. Create one with ./scripts/new_day.sh\n";
        return 1;
    }

    // Split arguments on whitespace so a single string like "2026 3 -e" (as sent by the
    // VS Code launch prompt) works the same as separate arguments.
    std::vector<std::string> args;
    for (int i = 1; i < argc; ++i)
    {
        std::istringstream words(argv[i]);
        for (std::string word; words >> word;)
        {
            args.push_back(word);
        }
    }

    std::vector<int> positional;
    std::optional<std::string> inputFile;
    std::optional<std::string> exampleName;

    for (size_t i = 0; i < args.size(); ++i)
    {
        std::string_view arg = args[i];
        if (arg == "-h" || arg == "--help")
        {
            printUsage();
            return 0;
        }
        else if (arg == "-l" || arg == "--list")
        {
            for (const auto& r : registry)
            {
                std::cout << r.year << " day " << r.day << "\n";
            }
            return 0;
        }
        else if (arg == "-e" || arg == "--example")
        {
            exampleName = "example.txt";
        }
        else if (arg.starts_with("-e") && parseInt(arg.substr(2)))
        {
            exampleName = "example" + std::string(arg.substr(2)) + ".txt";
        }
        else if (arg == "-i" || arg == "--input")
        {
            if (i + 1 >= args.size())
            {
                std::cerr << "--input requires a file argument\n";
                return 1;
            }
            inputFile = args[++i];
        }
        else if (auto n = parseInt(arg))
        {
            positional.push_back(*n);
        }
        else
        {
            std::cerr << "Unknown argument: " << arg << "\n\n";
            printUsage();
            return 1;
        }
    }

    const auto& latest = registry.back();
    int year = latest.year;
    int day = latest.day;
    if (positional.size() == 1)
    {
        day = positional[0];
    }
    else if (positional.size() == 2)
    {
        year = positional[0];
        day = positional[1];
    }
    else if (positional.size() > 2)
    {
        printUsage();
        return 1;
    }

    auto it = std::find_if(registry.begin(), registry.end(), [&](const auto& r) {
        return r.year == year && r.day == day;
    });
    if (it == registry.end())
    {
        std::cerr << "No solution registered for " << year << " day " << day << ".\n"
                  << "Create one with: ./scripts/new_day.sh " << year << " " << day << "\n";
        return 1;
    }

    auto solution = it->create();
    bool ok = false;
    if (inputFile)
    {
        ok = solution->Solve(*inputFile);
    }
    else if (exampleName)
    {
        ok = solution->Solve(solution->ResourceDir() / *exampleName);
    }
    else
    {
        ok = solution->Solve();
    }
    return ok ? 0 : 1;
}
