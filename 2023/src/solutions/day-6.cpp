#include <cstdint>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "aoclib.hpp"
#include "short_types.hpp"

struct RaceRecord
{
    uint64_t time = 0;
    uint64_t distance = 0;
};

static str_vec read_values(const std::string& line)
{
    std::istringstream input(line);
    std::string value;
    input >> value; // Skip the label.

    str_vec values;
    while (input >> value)
    {
        values.push_back(value);
    }
    return values;
}

void part_one(const std::vector<RaceRecord>& races)
{
    int total_options = 1;
    for(const RaceRecord& race_record : races)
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

void part_two(const RaceRecord& race)
{
    int total_options = 0;
    for(unsigned int i = 0; i <= race.time; i++)
    {
        if(i * (race.time - i) > race.distance){ total_options++; }
    }
    std::cout << total_options << "\n";
}

int main(int argc, char** argv)
{
    AoCLib::Setup(6, argc, argv);

    const str_vec lines = AoCLib::Input::asLines();
    const str_vec times = read_values(lines.at(0));
    const str_vec distances = read_values(lines.at(1));
    std::vector<RaceRecord> races;
    std::string combined_time, combined_distance;
    for (size_t i = 0; i < times.size(); i++)
    {
        const auto& time = times.at(i);
        const auto& distance = distances.at(i);
        races.push_back({std::stoull(time), std::stoull(distance)});
        combined_time += time;
        combined_distance += distance;
    }

    std::cout << "Part 1: ";
    part_one(races);
    std::cout << "Part 2: ";
    part_two({std::stoull(combined_time), std::stoull(combined_distance)});

    return 0;
}
