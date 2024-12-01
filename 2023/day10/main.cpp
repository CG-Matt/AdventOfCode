#include <stdio.h>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <file_parser.h>
#include <short_types.h>
#include <str_utils.h>

template<typename T>
using set = std::unordered_set<T>;

enum TravelDirection
{
    UP = 0,
    DOWN,
    LEFT,
    RIGHT
};

struct Point
{
    size_t x;
    size_t y;
    TravelDirection next_tile;
    bool visited;
};

const char* connect_left_symbols = "-J7";
const char* connect_right_symbols = "-LF";
const char* connect_top_symbols = "|LJ";
const char* connect_bottom_symbols = "|7F";
const char* direction_names[] = { "UP", "DOWN", "LEFT", "RIGHT" };

inline bool CheckPointsEqual(const Point* a, const Point* b)
{
    return a->x == b->x && a->y == b->y;
}

bool CheckConnects(char symbol, TravelDirection direction)
{
    const char* tile = nullptr;
    switch(direction)
    {
        case TravelDirection::UP: tile = connect_bottom_symbols; break;
        case TravelDirection::DOWN: tile = connect_top_symbols; break;
        case TravelDirection::LEFT: tile = connect_right_symbols; break;
        case TravelDirection::RIGHT: tile = connect_left_symbols; break;
    }
    while(*tile)
    {
        if(*tile == symbol) return true;
        tile++;
    }
    return false;
}

void MoveToNextTile(Point* node, const char_matrix* grid)
{
    // printf("Node %c (%lu, %lu) moved in direction %s to ", grid->at(node->y).at(node->x), node->x, node->y, direction_names[node->next_tile]);
    switch(node->next_tile)
    {
        case TravelDirection::UP:
            node->y--;
            switch(grid->at(node->y).at(node->x))
            {
                case '7':
                    node->next_tile = TravelDirection::LEFT;
                    break;
                case 'F':
                    node->next_tile = TravelDirection::RIGHT;
                    break;
            }
            break;
        case TravelDirection::DOWN:
            node->y++;
            switch(grid->at(node->y).at(node->x))
            {
                case 'J':
                    node->next_tile = TravelDirection::LEFT;
                    break;
                case 'L':
                    node->next_tile = TravelDirection::RIGHT;
                    break;
            }
            break;
        case TravelDirection::LEFT:
            node->x--;
            switch(grid->at(node->y).at(node->x))
            {
                case 'L':
                    node->next_tile = TravelDirection::UP;
                    break;
                case 'F':
                    node->next_tile = TravelDirection::DOWN;
                    break;
            }
            break;
        case TravelDirection::RIGHT:
            node->x++;
            switch(grid->at(node->y).at(node->x))
            {
                case '7':
                    node->next_tile = TravelDirection::DOWN;
                    break;
                case 'J':
                    node->next_tile = TravelDirection::UP;
                    break;
            }
            break;
    }
    // printf("%c (%lu, %lu)\n", grid->at(node->y).at(node->x), node->x, node->y);
}

void AddVisitedTile(set<std::string>* visited_set, Point* tile)
{
    printf("Visiting point %lu, %lu\n", tile->x, tile->y);
    visited_set->emplace(std::to_string(tile->x) + "," + std::to_string(tile->y));
}

void part_one()
{
    using std::string, std::vector, std::string_view;

    // char_matrix grid = parse_input_matrix("./day10/input_test.txt");
    char_matrix grid = parse_input_matrix("./day10/input_main.txt");

    Point start;

    for(size_t y = 0; y < grid.size(); y++)
    {
        for(size_t x = 0; x < grid.at(y).size(); x++)
        {
            char tile = grid.at(y).at(x);
            if(tile == '.') continue;

            if(tile == 'S')
            {
                start.x = x;
                start.y = y;
            }
        }
    }

    size_t distance = 0;

    // Make an algorythm that tranverses both possbile paths.
    // Once both pointers meet that's the farthest point

    Point path_a = start;
    Point path_b = start;

    // Setup initial condition

    // Setup path A
    if(path_a.y != 0 && CheckConnects(grid.at(path_a.y-1).at(path_a.x), TravelDirection::UP))
        path_a.next_tile = TravelDirection::UP;
    else if(path_a.y != grid.size() - 1 && CheckConnects(grid.at(path_a.y+1).at(path_a.x), TravelDirection::DOWN))
        path_a.next_tile = TravelDirection::DOWN;
    else if(path_a.x != 0 && CheckConnects(grid.at(path_a.y).at(path_a.x-1), TravelDirection::LEFT))
        path_a.next_tile = TravelDirection::LEFT;
    else if(path_a.x != grid.at(0).size() - 1 && CheckConnects(grid.at(path_a.y).at(path_a.x+1), TravelDirection::RIGHT))
        path_a.next_tile = TravelDirection::RIGHT;

    // Setup path B
    if(path_b.y != 0 && CheckConnects(grid.at(path_b.y-1).at(path_b.x), TravelDirection::UP) && path_a.next_tile != TravelDirection::UP)
        path_b.next_tile = TravelDirection::UP;
    else if(path_b.y != grid.size() - 1 && CheckConnects(grid.at(path_b.y+1).at(path_b.x), TravelDirection::DOWN) && path_a.next_tile != TravelDirection::DOWN)
        path_b.next_tile = TravelDirection::DOWN;
    else if(path_b.x != 0 && CheckConnects(grid.at(path_b.y).at(path_b.x-1), TravelDirection::LEFT) && path_a.next_tile != TravelDirection::LEFT)
        path_b.next_tile = TravelDirection::LEFT;
    else if(path_b.x != grid.at(0).size() - 1 && CheckConnects(grid.at(path_b.y).at(path_b.x+1), TravelDirection::RIGHT) && path_a.next_tile != TravelDirection::RIGHT)
        path_b.next_tile = TravelDirection::RIGHT;

    // printf("Path A will go in the direction %hhu\n", path_a.next_tile);
    // printf("Path B will go in the direction %hhu\n", path_b.next_tile);

    MoveToNextTile(&path_a, &grid);
    MoveToNextTile(&path_b, &grid);
    distance++;

    // Loop until points are the same
    while(!CheckPointsEqual(&path_a, &path_b))
    {
        // printf("The distance is currently %lu\n", distance);
        MoveToNextTile(&path_a, &grid);
        MoveToNextTile(&path_b, &grid);
        distance++;
    }

    printf("%lu\n", distance);
}

void part_two()
{
    using std::string, std::vector, std::string_view;

    char_matrix grid = parse_input_matrix("./day10/input_test_two.txt");
    // char_matrix grid = parse_input_matrix("./day10/input_main.txt");

    Point start;

    for(size_t y = 0; y < grid.size(); y++)
    {
        for(size_t x = 0; x < grid.at(y).size(); x++)
        {
            char tile = grid.at(y).at(x);
            if(tile == '.') continue;

            if(tile == 'S')
            {
                start.x = x;
                start.y = y;
            }
        }
    }

    printf("The starting point is %lu, %lu\n", start.x, start.y);

    set<string> visited_points;
    Point path_a = start;

    // Setup initial condition

    // Setup path A
    if(path_a.y != 0 && CheckConnects(grid.at(path_a.y-1).at(path_a.x), TravelDirection::UP))
        path_a.next_tile = TravelDirection::UP;
    else if(path_a.y != grid.size() - 1 && CheckConnects(grid.at(path_a.y+1).at(path_a.x), TravelDirection::DOWN))
        path_a.next_tile = TravelDirection::DOWN;
    else if(path_a.x != 0 && CheckConnects(grid.at(path_a.y).at(path_a.x-1), TravelDirection::LEFT))
        path_a.next_tile = TravelDirection::LEFT;
    else if(path_a.x != grid.at(0).size() - 1 && CheckConnects(grid.at(path_a.y).at(path_a.x+1), TravelDirection::RIGHT))
        path_a.next_tile = TravelDirection::RIGHT;

    // printf("Path A will go in the direction %hhu\n", path_a.next_tile);

    AddVisitedTile(&visited_points, &path_a);
    MoveToNextTile(&path_a, &grid);

    // Loop until points are the same
    while(!CheckPointsEqual(&path_a, &start))
    {
        AddVisitedTile(&visited_points, &path_a);
        MoveToNextTile(&path_a, &grid);
    }

    // for(const string& point_name : visited_points)
    // {
    //     printf("Visited point %s\n", point_name.data());
    // }

}

int main()
{
    std::cout << "Part 1: ";
    part_one();
    std::cout << "Part 2: ";
    part_two();

    return 0;
}
