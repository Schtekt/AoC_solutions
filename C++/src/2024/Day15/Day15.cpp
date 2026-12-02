#include "Day15.h"

#include <queue>

AoCSolution_2024_15::AoCSolution_2024_15():
AoCDaySolution({"2024", "15"})
{}

enum class RobotCommand
{
    Left,
    Up,
    Right,
    Down
};

using WallPositionVec = std::vector<std::pair<size_t, size_t>>;
using BoxPositionVec = std::vector<std::pair<size_t, size_t>>;
using Pos = std::pair<size_t, size_t>;

struct MapInfo
{
    WallPositionVec wallPositions;
    BoxPositionVec boxPositions;
    Pos robotPosition;
    std::queue<RobotCommand> commands;
};

MapInfo parseInput(std::vector<std::string> input)
{
    MapInfo info;

    size_t y = 0;
    for(; y < input.size(); y++)
    {
        const auto& line = input.at(y);
        
        if(line.empty())
        {
            break;
        }

        for(size_t x = 0; x < line.size(); x++)
        {
            switch(line.at(x))
            {
                case '#':
                {
                    auto& wallPos = info.wallPositions.emplace_back();
                    wallPos.first = x;
                    wallPos.second = y;
                    break;
                }
                case 'O':
                {
                    auto& boxPos = info.boxPositions.emplace_back();
                    boxPos.first = x;
                    boxPos.second = y;
                    break;
                }
                case '@':
                {
                    info.robotPosition.first = x;
                    info.robotPosition.second = y;
                }
            }
        }
    }

    for(; y < input.size(); y++)
    {
        const auto& line = input.at(y);

        for(size_t x = 0; x < line.size(); x++)
        {
            switch(line.at(x))
            {
                case '<':
                    info.commands.emplace(RobotCommand::Left);
                    break;
                case '^':
                    info.commands.emplace(RobotCommand::Up);
                    break;
                case '>':
                    info.commands.emplace(RobotCommand::Right);
                    break;
                case 'v':
                    info.commands.emplace(RobotCommand::Down);
                    break;
            }
        }
    }

    return info;
}

std::pair<size_t, size_t> getNextPosition(const std::pair<size_t, size_t>& currentPosition, RobotCommand cmd)
{
    std::pair<size_t, size_t> nextPosition = currentPosition;
    switch(cmd)
    {
        case RobotCommand::Left:
            nextPosition.first -= 1;
        break;
        case RobotCommand::Up:
            nextPosition.second -= 1;
        break;
        case RobotCommand::Right:
            nextPosition.first += 1;
        break;
        case RobotCommand::Down:
            nextPosition.second += 1;
        break;
    }

    return nextPosition;
}

bool attemptMove(MapInfo& info, std::vector<WallPositionVec::iterator>& affectedBoxPositions, Pos positionToCheck, RobotCommand direction)
{
    if(std::find(info.wallPositions.begin(), info.wallPositions.end(), positionToCheck) != info.wallPositions.end())
    {
        return false;
    }

    auto boxIt = std::find(info.boxPositions.begin(), info.boxPositions.end(), positionToCheck);
    if(boxIt != info.boxPositions.end())
    {
        affectedBoxPositions.push_back(boxIt);
        return attemptMove(info, affectedBoxPositions, getNextPosition(positionToCheck, direction), direction);
    }

    return true;
}

std::string AoCSolution_2024_15::PartOne()
{
    auto data = parseInput(m_input);

    while(!data.commands.empty())
    {
        std::vector<WallPositionVec::iterator> affectedBoxPositions;
        RobotCommand cmd = data.commands.front();
        data.commands.pop();
        bool result = attemptMove(data, affectedBoxPositions, getNextPosition(data.robotPosition, cmd), cmd);

        if(result)
        {
            for(auto& it : affectedBoxPositions)
            {
                auto& wallPos = *it;
                wallPos = getNextPosition(wallPos, cmd);
            }

            data.robotPosition = getNextPosition(data.robotPosition, cmd);
        }
    }

    size_t sum = 0;
    for(auto& pos : data.boxPositions)
    {
        sum += pos.first + 100 * pos.second;
    }
    return std::to_string(sum);
}

bool attemptWideMove(MapInfo& info, std::vector<WallPositionVec::iterator>& affectedBoxPositions, Pos positionToCheck, RobotCommand direction)
{
    for(auto& wallPos : info.wallPositions)
    {
        Pos leftWall = wallPos;
        leftWall.first += 1;
        if(wallPos == positionToCheck || leftWall == positionToCheck)
        {
            return false;
        }
    }

    for(auto boxIt = info.boxPositions.begin(); boxIt != info.boxPositions.end(); boxIt++)
    {
        Pos boxPos = *boxIt;
        Pos leftPartOfBoxPos = boxPos;
        leftPartOfBoxPos.first += 1;

        if(boxPos == positionToCheck || leftPartOfBoxPos == positionToCheck)
        {
            if(std::find(affectedBoxPositions.begin(), affectedBoxPositions.end(), boxIt) == affectedBoxPositions.end())
            {
                affectedBoxPositions.emplace_back(boxIt);
                if(!attemptWideMove(info, affectedBoxPositions, getNextPosition(boxPos, direction), direction)
                    || !attemptWideMove(info, affectedBoxPositions, getNextPosition(leftPartOfBoxPos, direction), direction))
                {
                    return false;
                }
            }
        }
    }

    return true;
}

std::string AoCSolution_2024_15::PartTwo()
{
    auto data = parseInput(m_input);

    for(auto& wallPos : data.wallPositions)
    {
        wallPos.first *= 2;
    }

    for(auto& boxPos : data.boxPositions)
    {
        boxPos.first *= 2;
    }

    data.robotPosition.first *= 2;

    while(!data.commands.empty())
    {
        std::vector<WallPositionVec::iterator> affectedBoxPositions;
        RobotCommand cmd = data.commands.front();
        data.commands.pop();
        bool result = attemptWideMove(data, affectedBoxPositions, getNextPosition(data.robotPosition, cmd), cmd);

        if(result)
        {
            for(auto& it : affectedBoxPositions)
            {
                auto& wallPos = *it;
                wallPos = getNextPosition(wallPos, cmd);
            }

            data.robotPosition = getNextPosition(data.robotPosition, cmd);
        }
    }

    size_t sum = 0;
    for(auto& pos : data.boxPositions)
    {
        sum += pos.first + 100 * pos.second;
    }
    return std::to_string(sum);
}

AOC_REGISTER(2024, 15, AoCSolution_2024_15);
