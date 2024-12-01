#include <iostream>
#include <string>
#include <vector>
#include <tuple>
#include <unordered_set>
#include <unordered_map>
#include <algorithm>
#include <file_parser.h>
#include <short_types.h>
#include <str_utils.h>

std::string digits = "0123456789";

static bool is_digit(char c)
{
    return std::find(digits.begin(), digits.end(), c) != digits.end();
}

static std::tuple<int, int> get_matrix_size(const char_matrix& matrix)
{
    int y = matrix.size();
    if(y == 0){ return {0, 0}; }
    int x = matrix.at(0).size();
    return {x, y};
}

struct PartNumber
{
    char* start = nullptr;
    char* end = nullptr;
    int value = 0;
};

void part_one()
{
    using std::string, std::tuple, std::vector, std::unordered_set, std::string_view;

    // char_matrix matrix = parse_input_matrix("./day3/input_test.txt");
    // string unique_tokens = get_input_tokens("./day3/input_test.txt", "\n.0123456789");
    char_matrix matrix = parse_input_matrix("./day3/input_main.txt");
    string unique_tokens = get_input_tokens("./day3/input_main.txt", "\n.0123456789");

    auto [x, y] = get_matrix_size(matrix);

    int max_x = x - 1;
    int max_y = y - 1;

    vector<tuple<int, int>> number_coords;

    for(int i = 0; i < y; i++) // y
    {
        for(int j = 0; j < x; j++) // x
        {
            char ch = matrix.at(i).at(j);
            if(!is_digit(ch)){ continue; }

            for(int k = -1; k < 2; k++) // y
            {
                if(i + k < 0 || i + k > max_y){ continue; }
                for(int l = -1; l < 2; l++) // x
                {
                    if(j + l < 0 || j + l > max_x){ continue; }
                    char search_ch = matrix.at(i+k).at(j+l);
                    if(std::find(unique_tokens.begin(), unique_tokens.end(), search_ch) == unique_tokens.end()){ continue; }
                    number_coords.push_back({j, i});
                }
            }
        }
    }

    std::vector<std::tuple<int, int, int>> indexed_numbers;

    for(auto& coord_set : number_coords)
    {
        auto [n_x, n_y] = coord_set;

        std::string number_digits;

        number_digits.push_back(matrix.at(n_y).at(n_x));

        int root = n_x;

        if(n_x - 1 >= 0)
        {
            if(is_digit(matrix.at(n_y).at(n_x - 1)))
            {
                number_digits.insert(0, 1, matrix.at(n_y).at(n_x - 1));
                root = n_x - 1;
                if(n_x - 2 >= 0)
                {
                    if(is_digit(matrix.at(n_y).at(n_x - 2)))
                    {
                        number_digits.insert(0, 1, matrix.at(n_y).at(n_x - 2));
                        root = n_x - 2;
                    }
                }
            }
        }
        if(n_x + 1 <= max_x)
        {
            if(is_digit(matrix.at(n_y).at(n_x + 1)))
            {
                number_digits.push_back(matrix.at(n_y).at(n_x + 1));
                if(n_x + 2 <= max_x)
                {
                    if(is_digit(matrix.at(n_y).at(n_x + 2)))
                    {
                        number_digits.push_back(matrix.at(n_y).at(n_x + 2));
                    }
                }
            }
        }

        indexed_numbers.push_back({root, n_y, std::stoi(number_digits)});
    }

    unordered_set<string> root_list;
    vector<int> part_numbers;
    // std::cout << "Number coordinates:\n";
    for(auto indexed_number : indexed_numbers)
    {
        auto [n_x, n_y, number] = indexed_number;
        // std::cout << "x: " << n_x + 1 << " y: " << n_y + 1 << " number: " << number << "\n";

        string coord_symbol = std::to_string(n_x) + "," + std::to_string(n_y);

        if(root_list.find(coord_symbol) != root_list.end()){ continue; }

        root_list.insert(coord_symbol);
        part_numbers.push_back(number);
    }

    int sum = 0;
    for(auto part_number : part_numbers)
    {
        sum += part_number;
    }
    std::cout << sum << "\n";
}

void part_two()
{
    using std::string, std::tuple, std::vector, std::unordered_set, std::string_view;

    // char_matrix matrix = parse_input_matrix("./day3/input_test.txt");
    char_matrix matrix = parse_input_matrix("./day3/input_main.txt");

    auto [size_x, size_y] = get_matrix_size(matrix);
    int max_x = size_x - 1;
    int max_y = size_y - 1;

    vector<int> gear_ratios;

    for(int i = 0; i < size_y; i++) // y
    {
        for(int j = 0; j < size_x; j++) // x
        {
            char ch = matrix.at(i).at(j);
            if(ch != '*'){ continue; }

            unordered_set<string> root_list;
            vector<int> numbers;

            for(int k = -1; k < 2; k++) // y
            {
                if(i + k < 0 || i + k > max_y){ continue; }
                for(int l = -1; l < 2; l++) // x
                {
                    if(j + l < 0 || j + l > max_x){ continue; }
                    char search_ch = matrix.at(i+k).at(j+l);
                    if(!is_digit(search_ch)){ continue; }

                    string number_digits;
                    number_digits.push_back(search_ch);

                    int root = j+l;

                    if(j+l - 1 >= 0)
                    {
                        if(is_digit(matrix.at(i+k).at(j+l-1)))
                        {
                            number_digits.insert(0, 1, matrix.at(i+k).at(j+l-1));
                            root--;
                            if(j+l - 2 >= 0)
                            {
                                if(is_digit(matrix.at(i+k).at(j+l-2)))
                                {
                                    number_digits.insert(0, 1, matrix.at(i+k).at(j+l-2));
                                    root--;
                                }
                            }
                        }
                    }
                    if(j+l + 1 <= max_x)
                    {
                        if(is_digit(matrix.at(i+k).at(j+l+1)))
                        {
                            number_digits.push_back(matrix.at(i+k).at(j+l+1));
                            if(j+l + 2 <= max_x)
                            {
                                if(is_digit(matrix.at(i+k).at(j+l+2)))
                                {
                                    number_digits.push_back(matrix.at(i+k).at(j+l+2));
                                }
                            }
                        }
                    }

                    string coord_symbol = std::to_string(root) + ',' + std::to_string(i+k);

                    if(root_list.find(coord_symbol) != root_list.end()){ continue; }

                    root_list.insert(coord_symbol);
                    numbers.push_back(std::stoi(number_digits));
                }
            }

            if(numbers.size() != 2){ continue; }

            gear_ratios.push_back(numbers.at(0) * numbers.at(1));
        }
    }

    int sum = 0;
    for(int ratio : gear_ratios)
    {
        sum += ratio;
    }

    std::cout << sum << "\n";
}

int main()
{
    std::cout << "Part 1: ";
    part_one();
    std::cout << "Part 2: ";
    part_two();

    return 0;
}