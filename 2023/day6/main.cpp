#include <stdio.h>
#include <iostream>
#include <string>
#include <tuple>
#include <vector>
#include <unordered_set>
#include <unordered_map>
#include <algorithm>
#include <file_parser.h>
#include <short_types.h>
#include <str_utils.h>

struct RaceRecord
{
    uint64_t time = 0;
    uint64_t distance = 0;
};

static const std::vector<RaceRecord> input_test =
{
    {7, 9},
    {15, 40},
    {30, 200}
};

static const std::vector<RaceRecord> input_main =
{
    {62, 553},
    {64, 1010},
    {91, 1473},
    {90, 1074}
};

void part_one()
{
    using std::string, std::vector, std::string_view;
    const vector<RaceRecord>& input = input_main;

    int total_options = 1;
    for(const RaceRecord& race_record : input)
    {
        int race_options = 0;
        for(unsigned int i = 0; i <= race_record.time; i++)
        {
            if(i * (race_record.time - i) > race_record.distance){ race_options++; }
        }
        total_options *= race_options;
    }
    std::cout << total_options << "\n";
}

void part_two()
{
    using std::string, std::vector, std::string_view;

    int total_options = 0;
    // RaceRecord race{71530, 940200};
    RaceRecord race{62649190, 553101014731074};
    for(unsigned int i = 0; i <= race.time; i++)
    {
        if(i * (race.time - i) > race.distance){ total_options++; }
    }
    std::cout << total_options << "\n";
}

int main()
{
    std::cout << "Part 1: ";
    part_one();
    std::cout << "Part 2: ";
    part_two();

    return 0;
}