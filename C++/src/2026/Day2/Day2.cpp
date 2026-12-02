#include "Day2.h"

#include <map>

AoCSolution_2026_2::AoCSolution_2026_2()
: AoCDaySolution({"2026", "2"})
{
}

std::string AoCSolution_2026_2::PartOne()
{
    // At most, a robot will travel six steps, to the same color it was standing on that is.
    // Lets assign numbers to each of the letters in the repeating pattern of "roygbv"
    // to make it easy to distinguish where the robot is standing

    std::map<char, int> waypointPlace;

    waypointPlace['r'] = 0;
    waypointPlace['o'] = 1;
    waypointPlace['y'] = 2;
    waypointPlace['g'] = 3;
    waypointPlace['b'] = 4;
    waypointPlace['v'] = 5;

    int currentPos = 0;

    std::string commandList = m_input[0];

    size_t count = 0;
    for(auto command : commandList)
    {
        int step = currentPos == waypointPlace[command] ? 6 : (6 + (waypointPlace[command] - currentPos)) % 6;
        count += step;
        currentPos = waypointPlace[command];
    }
    return std::to_string(count);
}

std::string AoCSolution_2026_2::PartTwo()
{

    std::map<char, int> waypointPlace;

    waypointPlace['r'] = 0;
    waypointPlace['o'] = 1;
    waypointPlace['y'] = 2;
    waypointPlace['g'] = 3;
    waypointPlace['b'] = 4;
    waypointPlace['v'] = 5;

    // Order doesn't really matter, since we can rearrange the letters as we like. Instead,
    // start by counting all different letters.
    std::map<char, int> letterCounts;

    std::string commandList = m_input[0];

    for(auto command : commandList)
    {
        letterCounts[command] += 1;
    }

    // From here, figure out which available command we can use to get the farthest distance.
    // If the robot is standing on a waypoint, the same waypoint is the maximum distance (6 steps)
    // if there are no commands to that waypoint left, use the waypoint that is placed before
    // it (if standing on 'r', this would be 'v' for example)

    // Sorted list of commands
    std::vector<char> sortedCommands{'r', 'o', 'y', 'g', 'b', 'v'};

    int currentPos = 0;

    size_t steps = 0;

    while(!letterCounts.empty())
    {
        char currentCommand = sortedCommands[currentPos];
        if(letterCounts.count(currentCommand) > 0)
        {
            steps += letterCounts[currentCommand] * 6;
            letterCounts.erase(currentCommand);
        }
        else
        {
            for(int i = 0; i < 6; i++)
            {
                int attemptedPos = (6 + currentPos - i) % 6;
                if(letterCounts.count(sortedCommands[attemptedPos]) > 0)
                {
                    // This is the new command! I is the number of steps taken.
                    steps += 6-i;
                    currentPos = attemptedPos;
                    letterCounts[sortedCommands[currentPos]] -= 1;
                    break;
                }
            }
        }
    }

    return std::to_string(steps);
}

AOC_REGISTER(2026, 2, AoCSolution_2026_2);
