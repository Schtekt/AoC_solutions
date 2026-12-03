#include "Day3.h"
#include <map>
AoCSolution_2026_3::AoCSolution_2026_3()
: AoCDaySolution({"2026", "3"})
{
}

// Note, these are bruteforce solutions, more efficient ways of solving this must exist

std::string AoCSolution_2026_3::PartOne()
{
    // In order not to duplicate squares, we need a certain source of truth. Therefore,
    // we will analyze the map and map out all trees. From each tree we check each tree "East" of this tree
    // and see if there are then any trees to the south of the eastern tree (on equal length), and finally one to the west of
    // the southern tree.

    size_t numSquares = 0;

    // Map out all trees
    std::vector<std::pair<size_t, size_t>> treeMap;

    size_t y = 0;
    for(auto line : m_input)
    {
        size_t x = 0;
        for(auto pos : line)
        {
            if(pos == '#')
            {
                // Hit tree, map it
                treeMap.emplace_back(x,y);
            }
            x++;
        }
        y++;
    }

    // For each tree, check all other trees to see if there are a matching combination for a square.
    for(auto tree : treeMap)
    {
        size_t xCoord = tree.first;
        size_t yCoord = tree.second;
        std::vector<std::pair<size_t, size_t>> eastwardTrees;
        std::copy_if(treeMap.begin(), treeMap.end(), std::back_inserter(eastwardTrees), 
        [xCoord, yCoord](std::pair<size_t, size_t> input){return input.second == yCoord && input.first > xCoord;});

        for(auto eastTree : eastwardTrees)
        {
            // If there is a tree at equal distance south of the first tree
            // AND
            // if there is a tree at equal distance south of the east tree,
            // Then we got a square.

            bool res = std::find(treeMap.begin(), treeMap.end(), std::make_pair(tree.first, eastTree.first - tree.first + tree.second)) != treeMap.end();

            if(res)
            {
                res = std::find(treeMap.begin(), treeMap.end(), std::make_pair(eastTree.first, eastTree.first - tree.first + tree.second)) != treeMap.end();
            }

            numSquares += res;
        }
    }
    return std::to_string(numSquares);
}

std::string AoCSolution_2026_3::PartTwo()
{
    // Apply same logic as before, but expand it to check trees on the south-eastern diagonal.

    size_t numSquares = 0;

    std::vector<std::pair<size_t, size_t>> treeMap;

    size_t y = 0;
    for(auto line : m_input)
    {
        size_t x = 0;
        for(auto pos : line)
        {
            if(pos == '#')
            {
                // Hit tree, map it
                treeMap.emplace_back(x,y);
            }
            x++;
        }
        y++;
    }

    // For each tree, check all other trees to see if there are a matching combination for a square.
    for(auto tree : treeMap)
    {
        size_t xCoord = tree.first;
        size_t yCoord = tree.second;
        std::vector<std::pair<size_t, size_t>> eastwardTrees;
        std::copy_if(treeMap.begin(), treeMap.end(), std::back_inserter(eastwardTrees), 
        [xCoord, yCoord](std::pair<size_t, size_t> input){return input.second >= yCoord && input.first > xCoord;});

        for(auto eastTree : eastwardTrees)
        {
            // If there is a tree at equal distance south of the first tree
            // AND
            // if there is a tree at equal distance south of the east tree,
            // Then we got a square.

            std::pair<size_t, size_t> southernmostTree(eastTree.first + (eastTree.second - tree.second), eastTree.second - (eastTree.first - tree.first));
            std::pair<size_t, size_t> westernTree(tree.first + (eastTree.second - tree.second), tree.second - (eastTree.first - tree.first));

            bool res = std::find(treeMap.begin(), treeMap.end(), southernmostTree) != treeMap.end();

            if(res)
            {
                res = std::find(treeMap.begin(), treeMap.end(), westernTree) != treeMap.end();
            }

            numSquares += res;
        }
    }
    return std::to_string(numSquares);
}

AOC_REGISTER(2026, 3, AoCSolution_2026_3);
