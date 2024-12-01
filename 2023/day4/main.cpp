#include <iostream>
#include <string>
#include <tuple>
#include <vector>
#include <unordered_set>
#include <algorithm>
#include <file_parser.h>
#include <short_types.h>
#include <str_utils.h>

void part_one()
{
    using std::string, std::vector, std::unordered_set, std::string_view;

    // str_vec lines = parse_input("./day4/input_test.txt");
    str_vec lines = parse_input("./day4/input_main.txt");

    int total_points = 0;

    for(string& s_line : lines)
    {
        string_view line(s_line);
        strv_vec card_data = split_string(split_string(line, ": ").at(1), " | ");
        string_view sv_winning_numbers = card_data.at(0);
        string_view sv_your_numbers = card_data.at(1);
        strv_vec svv_winning_numbers = split_string(sv_winning_numbers, " ");
        strv_vec svv_your_numbers = split_string(sv_your_numbers, " ");
        unordered_set<int> i_winning_numbers;
        unordered_set<int> i_your_numbers;
        for(auto const& winning_number : svv_winning_numbers){ i_winning_numbers.insert(std::stoi(winning_number.data())); }
        for(auto const& your_number : svv_your_numbers){ i_your_numbers.insert(std::stoi(your_number.data())); }
        vector<int> matching_numbers;
        for(auto const& winning_number : i_winning_numbers)
        {
            if(i_your_numbers.find(winning_number) == i_your_numbers.end()){ continue; }
            matching_numbers.push_back(winning_number);
        }
    
        if(matching_numbers.size() == 0){ continue; }
        
        int points = 1;
        for(int i = 1; i < matching_numbers.size(); i++){ points *= 2; }
        total_points += points;
    }

    std::cout << total_points << "\n";
}

void part_two()
{
    using std::string, std::tuple, std::vector, std::unordered_set, std::string_view;

    vector<int> card_scores;
    vector<size_t> scratch_cards;

    // str_vec lines = parse_input("./day4/input_test.txt");
    str_vec lines = parse_input("./day4/input_main.txt");

    for(size_t i = 0; i < lines.size(); i++)
    {
        string_view line(lines.at(i));
        strv_vec card_data = split_string(split_string(line, ": ").at(1), " | ");
        strv_vec s_winning_numbers = split_string(card_data.at(0), " ");
        strv_vec s_your_numbers = split_string(card_data.at(1), " ");
        unordered_set<int> i_winning_numbers;
        unordered_set<int> i_your_numbers;
        for(auto const& winning_number : s_winning_numbers){ i_winning_numbers.insert(std::stoi(winning_number.data())); }
        for(auto const& your_number : s_your_numbers){ i_your_numbers.insert(std::stoi(your_number.data())); }
        vector<int> matching_numbers;
        for(auto const& winning_number : i_winning_numbers)
        {
            if(i_your_numbers.find(winning_number) == i_your_numbers.end()){ continue; }
            matching_numbers.push_back(winning_number);
        }
        card_scores.push_back(matching_numbers.size());
        scratch_cards.push_back(1);
    }
    int total_card_count = 0;
    for(size_t i = 0; i < scratch_cards.size(); i++)
    {
        int c_card_value = card_scores.at(i);
        int c_card_count = scratch_cards.at(i);
        for(size_t j = 0; j < c_card_value; j++)
        {
            scratch_cards.at(i + j + 1) += c_card_count;
        }
        total_card_count += c_card_count;
    }
    std::cout << total_card_count << "\n";
}

int main()
{
    std::cout << "Part 1: ";
    part_one();
    std::cout << "Part 2: ";
    part_two();

    return 0;
}