#include "file_parser.h"
#include <stdio.h>
#include <iostream>
#include <algorithm>
#include <unordered_set>
#include <fstream>
#include <sstream>

std::string read_input(const char* file_path)
{
    std::ifstream file_d(file_path);
    if(!file_d.is_open()){ puts("Unable to open requested file, exiting..."); exit(EXIT_FAILURE); }
    std::stringstream buf;
    buf << file_d.rdbuf();
    return buf.str();
}

std::vector<std::string> parse_input(const std::string& file_path)
{
    std::vector<std::string> out;
    std::ifstream file_d(file_path);
    if(!file_d.is_open()){ std::cout << "Unable to open requested file, exiting..."; exit(EXIT_FAILURE); }
    std::stringstream buffer;
    buffer << file_d.rdbuf();
    std::string file_contents = buffer.str();
    std::string char_buffer;
    for(char ch : file_contents)
    {
        if(ch != '\n'){ char_buffer.push_back(ch); continue; }
        out.push_back(char_buffer);
        char_buffer.clear();
    }
    out.push_back(char_buffer);
    return out;
}

// std::vector<std::vector<std::string>> parse_input_sections(const std::string& file_path)
// {

// }

std::vector<std::vector<char>> parse_input_matrix(const std::string& file_path)
{
    std::vector<std::vector<char>> out;
    std::ifstream file_d(file_path);
    if(!file_d.is_open()){ std::cout << "Unable to open requested file, exitng..."; exit(EXIT_FAILURE); }
    std::stringstream buffer;
    buffer << file_d.rdbuf();
    std::string file_contents = buffer.str();
    for(size_t i = 0; i < file_contents.size(); i++)
    {
        char ch = file_contents.at(i);
        std::vector<char> line;
        while(ch != '\n')
        {
            line.push_back(ch);
            if(i + 1 == file_contents.size()){ break; }
            i++;
            ch = file_contents.at(i);
        }
        out.push_back(line);
    }
    return out;
}

std::string get_input_tokens(const std::string& file_path, const std::string& exclude_list)
{
    std::string out;
    std::ifstream file_d(file_path);
    if(!file_d.is_open()){ std::cout << "Unable to open requested file, exitng..."; exit(EXIT_FAILURE); }
    std::stringstream buffer;
    buffer << file_d.rdbuf();
    std::string file_contents = buffer.str();
    std::unordered_set<char> token_buffer;
    for(char ch : file_contents)
    {
        if(token_buffer.find(ch) != token_buffer.end()){ continue; }
        if(std::find(exclude_list.begin(), exclude_list.end(), ch) != exclude_list.end()){ continue; }

        token_buffer.insert(ch);
        out.push_back(ch);
    }
    return out;
}