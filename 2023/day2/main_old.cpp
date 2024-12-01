#include <iostream>
#include <string>
#include <vector>
#include <file_parser.h>
#include <short_types.h>

struct Subset
{
    uint8_t red = 0;
    uint8_t green = 0;
    uint8_t blue = 0;
};

struct Game
{
    uint8_t game_id = 0;
    bool possible = true;
    std::vector<Subset> cubes;
    uint8_t min_red = 0;
    uint8_t min_green = 0;
    uint8_t min_blue = 0;
    uint32_t power = 0;
};

static std::vector<std::string_view> split_string(std::string_view str, std::string_view delim)
{
    std::vector<std::string_view> out;
    size_t idx = 0;
    while((idx = str.find(delim)) != std::string::npos)
    {
        out.push_back(str.substr(0, idx));
        str.remove_prefix(idx + delim.size());
    }
    out.push_back(str);
    return out;
}

void part_one()
{
    using std::string, std::vector, std::string_view;

    // str_vec lines = parse_input("./day2/input_test.txt");
    str_vec lines = parse_input("./day2/input_main.txt");

    vector<Game> games;

    int sum = 0;

    for(auto s_line : lines)
    {
        Game game;

        string_view line(s_line);
        line.remove_prefix(5);

        vector<string_view> game_pair = split_string(line, ": ");

        game.game_id = std::stoi(game_pair.at(0).data());

        vector<string_view> subsets = split_string(game_pair.at(1), "; ");

        for(auto set : subsets)
        {
            Subset subset;
            vector<string_view> cubes = split_string(set, ", ");
            for(auto cube : cubes)
            {
                vector<string_view> pair = split_string(cube, " ");
                uint8_t count = std::stoi(pair.at(0).data());
                string_view color = pair.at(1);
                if(color == "red")
                {
                    subset.red = count;
                    if(count > 12){ game.possible = false; }
                }
                if(color == "green")
                {
                    subset.green = count;
                    if(count > 13){ game.possible = false; }
                }
                if(color == "blue")
                {
                    subset.blue = count;
                    if(count > 14){ game.possible = false; }
                }
            }
            game.cubes.push_back(subset);
        }

        if(game.possible){ sum += game.game_id; }
        games.push_back(game);
    }

    std::cout << sum << std::endl;
}

void part_two()
{
    using std::string, std::vector, std::string_view;

    // str_vec lines = parse_input("./day2/input_test.txt");
    str_vec lines = parse_input("./day2/input_main.txt");

    vector<Game> games;

    int sum = 0;

    for(auto s_line : lines)
    {
        Game game;

        string_view line(s_line);
        line.remove_prefix(5);

        vector<string_view> game_pair = split_string(line, ": ");

        game.game_id = std::stoi(game_pair.at(0).data());

        vector<string_view> subsets = split_string(game_pair.at(1), "; ");

        for(auto set : subsets)
        {
            Subset subset;
            vector<string_view> cubes = split_string(set, ", ");
            for(auto cube : cubes)
            {
                vector<string_view> pair = split_string(cube, " ");
                uint8_t count = std::stoi(pair.at(0).data());
                string_view color = pair.at(1);
                if(color == "red")
                {
                    if(count > game.min_red){ game.min_red = count; }
                }
                if(color == "green")
                {
                    if(count > game.min_green){ game.min_green = count; }
                }
                if(color == "blue")
                {
                    if(count > game.min_blue){ game.min_blue = count; }
                }
            }
            game.cubes.push_back(subset);
        }

        game.power = game.min_red * game.min_green * game.min_blue;
        // std::cout << "Game " << (uint16_t)game.game_id << ": " << game.power << std::endl;
        sum += game.power;
        games.push_back(game);
    }

    std::cout << sum << std::endl;
}

int main()
{
    std::cout << "Part 1: ";
    part_one();
    std::cout << "Part 2: ";
    part_two();

    return 0;
}