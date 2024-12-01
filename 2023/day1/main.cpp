#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <file_parser.h>
#include <short_types.h>

static const std::unordered_set<char> numbers = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9'};

static const std::unordered_map<std::string_view, char> name_to_num =
{
    { "zero", '0' },
    { "one", '1' },
    { "two", '2' },
    { "three", '3' },
    { "four", '4' },
    { "five", '5' },
    { "six", '6' },
    { "seven", '7' },
    { "eight", '8' },
    { "nine", '9' }
};

void part_one()
{
    using std::string;

    // str_vec lines = parse_input("./day1/input_test.txt");
    str_vec lines = parse_input("./day1/input_main.txt");
    str_vec cal_val;

    for(string line : lines)
    {
        string temp;
        temp += line.at(line.find_first_of("0123456789"));
        temp += line.at(line.find_last_of("0123456789"));
        cal_val.push_back(temp);
    }

    int sum = 0;
    for(string val : cal_val){ sum += std::stoi(val); }

    std::cout << sum << std::endl;
}

void part_two()
{
    using std::string;

    // str_vec lines = parse_input("./day1/input_test.txt");
    str_vec lines = parse_input("./day1/input_main.txt");
    str_vec cal_val;

    for(string line : lines)
    {
        string out_buf;

        // First Digit
        for(char* ptr = &line.front(); ptr != &line.back() + 1; ptr++)
        {
            if(numbers.find(*ptr) != numbers.end()){ out_buf.push_back(*ptr); break; }
            std::string_view word_buffer(ptr, 5);
            if(name_to_num.find(word_buffer) != name_to_num.end()){ out_buf.push_back(name_to_num.at(word_buffer)); break; }
            word_buffer.remove_suffix(1);
            if(name_to_num.find(word_buffer) != name_to_num.end()){ out_buf.push_back(name_to_num.at(word_buffer)); break; }
            word_buffer.remove_suffix(1);
            if(name_to_num.find(word_buffer) != name_to_num.end()){ out_buf.push_back(name_to_num.at(word_buffer)); break; }
        }

        // Last Digit
        for(char* ptr = &line.back(); ptr != &line.front() - 1; ptr--)
        {
            if(numbers.find(*ptr) != numbers.end()){ out_buf.push_back(*ptr); break; }
            std::string_view word_buffer(ptr, 5);
            if(name_to_num.find(word_buffer) != name_to_num.end()){ out_buf.push_back(name_to_num.at(word_buffer)); break; }
            word_buffer.remove_suffix(1);
            if(name_to_num.find(word_buffer) != name_to_num.end()){ out_buf.push_back(name_to_num.at(word_buffer)); break; }
            word_buffer.remove_suffix(1);
            if(name_to_num.find(word_buffer) != name_to_num.end()){ out_buf.push_back(name_to_num.at(word_buffer)); break; }
        }
        cal_val.push_back(out_buf);
    }

    int sum = 0;
    for(string val : cal_val){ sum += std::stoi(val); }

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