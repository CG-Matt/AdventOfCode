#pragma once

#include "common-types.hpp"

namespace AoCLib
{
    /**
     * Setup function for global state which can later be queried.
     */
    void Setup(int day, int argc, char** argv);

    void PrintUsage();

    namespace Input
    {
        std::string full();

        std::vector<std::string> asLines();

        std::vector<std::vector<char>> asMatrix();

        std::string uniqueCharacters(const std::string& exclude_list);
    }

}