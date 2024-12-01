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
#include <thread>

struct SeedList
{
    uint64_t seed_range_start = -1;
    uint64_t length = 0;
};

struct MapEntry
{
    uint64_t dest_range_start = -1;
    uint64_t src_range_start = -1;
    uint64_t src_range_end = -1;

    MapEntry(uint64_t dest_range_start, uint64_t src_range_start, uint64_t length)
    {
        this->dest_range_start = dest_range_start;
        this->src_range_start = src_range_start;
        this->src_range_end = src_range_start + length;
    }
};

static uint64_t seed_map(std::vector<MapEntry> maps, uint64_t seed)
{
    auto it = maps.begin();
    while(it < maps.end())
    {
        if(seed >= it->src_range_start && seed < it->src_range_end){ break; }
        it++;
    }
    // auto it = std::find_if(maps.begin(), maps.end(), [seed](MapEntry& map)
    // {
    //     return seed >= map.src_range_start && seed < map.src_range_end;
    // });

    if(it == maps.end()){ return seed; }

    return it->dest_range_start + seed - it->src_range_start;
}

// void map_seed_to_location(std::vector<uint64_t>& output, SeedList seed_list)
// {
//     for(size_t i = 0; i < seed_list.length; i++)
//     {
//         uint64_t seed = seed_list.seed_range_start + i;
//         uint64_t soil = seed_map(seed_to_soil_maps, seed);
//         uint64_t fertiliser = seed_map(soil_to_fertiliser_maps, soil);
//         uint64_t water = seed_map(fertiliser_to_water_maps, fertiliser);
//         uint64_t light = seed_map(water_to_light_maps, water);
//         uint64_t temperature = seed_map(light_to_temperature_maps, light);
//         uint64_t humidity = seed_map(temperature_to_humidity_maps, temperature);
//         uint64_t location = seed_map(humidity_to_location_maps, humidity);

//         locations.push_back(location);
//     }
// }

void part_one()
{
    using std::string, std::vector, std::unordered_set, std::unordered_map, std::string_view;

    // string file_contents = read_input("./day5/input_test.txt");
    string file_contents = read_input("./day5/input_main.txt");

    strv_vec sections = split_string(file_contents, "\n\n");

    sections.at(0).remove_prefix(7);

    vector<uint64_t> seeds = map_stoull(split_string(sections.at(0), " "));

    vector<MapEntry> seed_to_soil_maps;
    vector<MapEntry> soil_to_fertiliser_maps;
    vector<MapEntry> fertiliser_to_water_maps;
    vector<MapEntry> water_to_light_maps;
    vector<MapEntry> light_to_temperature_maps;
    vector<MapEntry> temperature_to_humidity_maps;
    vector<MapEntry> humidity_to_location_maps;

    for(size_t i = 1; i < sections.size(); i++)
    {
        string_view section = sections.at(i);
        strv_vec lines = split_string(section, "\n");
        lines.erase(lines.begin());
        for(const string_view& line : lines)
        {
            vector<uint64_t> numbers = map_stoull(split_string(line, " ")); // dest_start src_start length
            MapEntry entry(numbers.at(0), numbers.at(1), numbers.at(2));
            switch(i)
            {
                case 1: seed_to_soil_maps.push_back(entry); break;
                case 2: soil_to_fertiliser_maps.push_back(entry); break;
                case 3: fertiliser_to_water_maps.push_back(entry); break;
                case 4: water_to_light_maps.push_back(entry); break;
                case 5: light_to_temperature_maps.push_back(entry); break;
                case 6: temperature_to_humidity_maps.push_back(entry); break;
                case 7: humidity_to_location_maps.push_back(entry); break;
            }
        }
    }

    vector<uint64_t> locations;

    for(uint64_t seed : seeds)
    {
        uint64_t soil = seed_map(seed_to_soil_maps, seed);
        uint64_t fertiliser = seed_map(soil_to_fertiliser_maps, soil);
        uint64_t water = seed_map(fertiliser_to_water_maps, fertiliser);
        uint64_t light = seed_map(water_to_light_maps, water);
        uint64_t temperature = seed_map(light_to_temperature_maps, light);
        uint64_t humidity = seed_map(temperature_to_humidity_maps, temperature);
        uint64_t location = seed_map(humidity_to_location_maps, humidity);

        locations.push_back(location);
    }

    std::cout << *std::min_element(locations.begin(), locations.end()) << "\n";
}

void part_two()
{
    using std::string, std::vector, std::unordered_set, std::unordered_map, std::string_view;

    // string file_contents = read_input("./day5/input_test.txt");
    string file_contents = read_input("./day5/input_main.txt");

    strv_vec sections = split_string(file_contents, "\n\n");

    sections.at(0).remove_prefix(7);

    vector<uint64_t> raw_seeds = map_stoull(split_string(sections.at(0), " "));

    vector<SeedList> seeds;
    for(size_t i = 0; i < raw_seeds.size(); i+=2)
    {
        seeds.push_back({raw_seeds.at(i), raw_seeds.at(i+1)});
    }

    vector<MapEntry> seed_to_soil_maps;
    vector<MapEntry> soil_to_fertiliser_maps;
    vector<MapEntry> fertiliser_to_water_maps;
    vector<MapEntry> water_to_light_maps;
    vector<MapEntry> light_to_temperature_maps;
    vector<MapEntry> temperature_to_humidity_maps;
    vector<MapEntry> humidity_to_location_maps;

    for(size_t i = 1; i < sections.size(); i++)
    {
        string_view section = sections.at(i);
        strv_vec lines = split_string(section, "\n");
        lines.erase(lines.begin());
        for(const string_view& line : lines)
        {
            vector<uint64_t> numbers = map_stoull(split_string(line, " ")); // dest_start src_start length
            MapEntry entry(numbers.at(0), numbers.at(1), numbers.at(2));
            switch(i)
            {
                case 1: seed_to_soil_maps.push_back(entry); break;
                case 2: soil_to_fertiliser_maps.push_back(entry); break;
                case 3: fertiliser_to_water_maps.push_back(entry); break;
                case 4: water_to_light_maps.push_back(entry); break;
                case 5: light_to_temperature_maps.push_back(entry); break;
                case 6: temperature_to_humidity_maps.push_back(entry); break;
                case 7: humidity_to_location_maps.push_back(entry); break;
            }
        }
    }

    vector<uint64_t> locations;

    for(SeedList& seed_list : seeds)
    {
        for(size_t i = 0; i < seed_list.length; i++)
        {
            uint64_t seed = seed_list.seed_range_start + i;
            uint64_t soil = seed_map(seed_to_soil_maps, seed);
            // uint64_t fertiliser = seed_map(soil_to_fertiliser_maps, soil);
            // uint64_t water = seed_map(fertiliser_to_water_maps, fertiliser);
            // uint64_t light = seed_map(water_to_light_maps, water);
            // uint64_t temperature = seed_map(light_to_temperature_maps, light);
            // uint64_t humidity = seed_map(temperature_to_humidity_maps, temperature);
            // uint64_t location = seed_map(humidity_to_location_maps, humidity);

            // locations.push_back(location);
        }
    }

    // std::cout << *std::min_element(locations.begin(), locations.end()) << "\n";
}

int main()
{
    std::cout << "Part 1: ";
    part_one();
    std::cout << "Part 2: ";
    part_two();

    return 0;
}