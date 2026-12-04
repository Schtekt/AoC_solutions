#include "Day4.h"

#include <iostream>

AoCSolution_2026_4::AoCSolution_2026_4()
: AoCDaySolution({"2026", "4"})
{
}

const std::vector<char> instructions{'r', 'o', 'y', 'g', 'b', 'v'};

bool p1VerifyBarCode(const std::string& barcode, std::vector<char> instructionSet)
{
    // Check if there needs to be a rule for any '?' instructions
    for(size_t i = 0; i < instructionSet.size(); i++)
    {
        if(instructionSet[i] == '?')
        {
            for(size_t j = i + instructionSet.size(); j < barcode.length(); j+= instructionSet.size())
            {
                if(barcode[j] != '?')
                {
                    instructionSet[i] = barcode[j];
                    break;
                }
            }
        }
    }

    for(size_t i = 0; i < barcode.length(); i++)
    {
        if(barcode[i] != '?' && instructionSet[i % instructionSet.size()] != barcode[i])
        {
            return false;
        }
    }
    return true;
}

std::string AoCSolution_2026_4::PartOne()
{
    size_t numInstructions = 0;

    for(const auto& barcode : m_input)
    {
        std::vector<char> instructionSet;
        for(auto instruction : barcode)
        {
            instructionSet.emplace_back(instruction);

            if(p1VerifyBarCode(barcode, instructionSet))
            {
                numInstructions += instructionSet.size();
                break;
            }
        }
    }
    return std::to_string(numInstructions);
}

std::string AoCSolution_2026_4::PartTwo()
{
    size_t numInstructions = 0;

    std::string longLine;

    for(const auto& barcode : m_input)
    {
        longLine += barcode;
    }

    std::vector<char> instructionSet;
    for(auto instruction : longLine)
    {
        instructionSet.emplace_back(instruction);

        if(p1VerifyBarCode(longLine, instructionSet))
        {
            numInstructions += instructionSet.size();
            break;
        }
    }
    return std::to_string(numInstructions);
}

AOC_REGISTER(2026, 4, AoCSolution_2026_4);
