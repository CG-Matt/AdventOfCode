#include <stdio.h>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include "aoclib.hpp"
#include "short_types.hpp"
#include "str_utils.hpp"

void part_one()
{
    using std::string, std::vector, std::string_view;

    str_vec lines = AoCLib::Input::asLines();

    size_t pattern_sum = 0;

    for(string& line : lines)
    {
        strv_vec s_numbers = split_string(line, " ");
        int_vec numbers = map_stoi(s_numbers);

        bool are_zero = false;
        vector<int_vec> sequence_stack;
        int_vec& sequence = numbers;

        sequence_stack.push_back(numbers);

        while(!are_zero)
        {
            // for(size_t i = 0; i < sequence_stack.size(); i++)
                // printf("  ");

            // for(int element : sequence_stack.back())
            // {
                // printf("%02d  ", element);
            // }
            // printf("\n");
            
            are_zero = true;
            sequence = sequence_stack.back();
            sequence_stack.push_back(int_vec());
            for(size_t i = 0; i < sequence.size(); i++)
            {
                if(i == 0) continue;
                int difference = sequence[i] - sequence[i - 1];
                sequence_stack.back().push_back(difference);
                if(difference) are_zero = false;
            }
        }

        int new_number = 0;
        while(!sequence_stack.empty())
        {
            new_number += sequence_stack.back().back();
            sequence_stack.pop_back();
        }
        // printf("New number of line %s is %i,\n", line.data(), new_number);
        pattern_sum += new_number;
    }

    printf("%lu\n", pattern_sum);
}

void part_two()
{
    using std::string, std::vector, std::string_view;

    str_vec lines = AoCLib::Input::asLines();

    size_t pattern_sum = 0;

    for(string& line : lines)
    {
        strv_vec s_numbers = split_string(line, " ");
        int_vec numbers = map_stoi(s_numbers);

        bool are_zero = false;
        vector<int_vec> sequence_stack;
        int_vec& sequence = numbers;

        sequence_stack.push_back(numbers);

        while(!are_zero)
        {
            // for(size_t i = 0; i < sequence_stack.size(); i++)
                // printf("  ");

            // for(int element : sequence_stack.back())
            // {
                // printf("%02d  ", element);
            // }
            // printf("\n");
            
            are_zero = true;
            sequence = sequence_stack.back();
            sequence_stack.push_back(int_vec());
            for(size_t i = 0; i < sequence.size(); i++)
            {
                if(i == 0) continue;
                int difference = sequence[i] - sequence[i - 1];
                sequence_stack.back().push_back(difference);
                if(difference) are_zero = false;
            }
        }

        int new_number = 0;
        while(!sequence_stack.empty())
        {
            new_number = sequence_stack.back().front() - new_number;
            sequence_stack.pop_back();
        }
        // printf("New number of line %s is %i,\n", line.data(), new_number);
        pattern_sum += new_number;
    }

    printf("%lu\n", pattern_sum);
}

int main(int argc, char** argv)
{
    AoCLib::Setup(9, argc, argv);

    std::cout << "Part 1: ";
    part_one();
    std::cout << "Part 2: ";
    part_two();

    return 0;
}
