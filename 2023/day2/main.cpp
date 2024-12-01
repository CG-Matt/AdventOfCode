#include <iostream>
#include <string>
#include <vector>
#include <file_parser.h>
#include <short_types.h>

struct Game
{
    uint8_t game_id = 0;
    bool possible = true;
    uint8_t min_red = 0;
    uint8_t min_green = 0;
    uint8_t min_blue = 0;
};

static strv_vec split_string(std::string_view str, std::string_view delim)
{
    strv_vec out;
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

    int sum = 0;
    for(auto s_line : lines)
    {
        Game game;
        string_view line(s_line);
        line.remove_prefix(5);
        strv_vec game_pair = split_string(line, ": ");
        game.game_id = std::stoi(game_pair.at(0).data());
        strv_vec subsets = split_string(game_pair.at(1), "; ");

        for(auto set : subsets)
        {
            strv_vec cubes = split_string(set, ", ");
            for(auto cube : cubes)
            {
                strv_vec pair = split_string(cube, " ");
                uint8_t count = std::stoi(pair.at(0).data());
                string_view color = pair.at(1);
                if(color == "red" && count > 12){ game.possible = false; }
                if(color == "green" && count > 13){ game.possible = false; }
                if(color == "blue" && count > 14){ game.possible = false; }
            }
        }

        if(game.possible){ sum += game.game_id; }
    }
    std::cout << sum << std::endl;
}

void part_two()
{
    using std::string, std::vector, std::string_view;

    // str_vec lines = parse_input("./day2/input_test.txt");
    str_vec lines = parse_input("./day2/input_main.txt");

    int sum = 0;
    for(auto s_line : lines)
    {
        Game game;
        string_view line(s_line);
        strv_vec game_pair = split_string(line, ": ");
        strv_vec subsets = split_string(game_pair.at(1), "; ");

        for(auto set : subsets)
        {
            strv_vec cubes = split_string(set, ", ");
            for(auto cube : cubes)
            {
                strv_vec pair = split_string(cube, " ");
                uint8_t count = std::stoi(pair.at(0).data());
                string_view color = pair.at(1);
                if(color == "red" && count > game.min_red){ game.min_red = count; }
                if(color == "green" && count > game.min_green){ game.min_green = count; }
                if(color == "blue" && game.min_blue){ game.min_blue = count; }
            }
        }
        sum += game.min_red * game.min_green * game.min_blue;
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