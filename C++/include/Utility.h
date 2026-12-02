#pragma once
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

struct InputDate
{
    const char* year;
    const char* day;
};

class AoCDaySolution
{
public:
    AoCDaySolution(InputDate&& date);
    virtual ~AoCDaySolution() = default;

    virtual std::string PartOne() = 0;

    virtual std::string PartTwo() = 0;

    // Solve using Resources/<year>/day_<day>/input.txt
    bool Solve();
    // Solve using an arbitrary input file (e.g. an example input).
    bool Solve(const std::filesystem::path& inputFile);

    // Resources/<year>/day_<day>/ for this solution.
    std::filesystem::path ResourceDir() const;

protected:
    std::vector<std::string> m_input; // Input split into lines (no trailing '\n').
    std::string m_rawInput;           // The entire input file, untouched.
    InputDate m_date;

private:
    void printResult();
    bool readData(const std::filesystem::path& inputFile);
};

// ---------------------------------------------------------------------------
// Solution registry. Put AOC_REGISTER(year, day, ClassName) at the bottom of a
// day's .cpp file and it becomes runnable as `aoc <year> <day>`, no main.cpp
// edits needed.
// ---------------------------------------------------------------------------
namespace aoc
{
    using Factory = std::unique_ptr<AoCDaySolution> (*)();

    struct Registration
    {
        int year;
        int day;
        Factory create;
    };

    std::vector<Registration>& Registry();

    struct Registrar
    {
        Registrar(int year, int day, Factory create);
    };

    std::filesystem::path ResourceRoot();
}

#define AOC_REGISTER(Year, Day, Class)                                                   \
    static const ::aoc::Registrar aocRegistrar_##Year##_##Day{                           \
        Year, Day, []() -> std::unique_ptr<AoCDaySolution> { return std::make_unique<Class>(); }}
