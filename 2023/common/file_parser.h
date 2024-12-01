#pragma once

#include <string>
#include <string_view>
#include <vector>

std::string read_input(const char* file_path);
std::vector<std::string> parse_input(const std::string& file_path);
std::vector<std::vector<char>> parse_input_matrix(const std::string& file_path);
std::string get_input_tokens(const std::string& file_path, const std::string& exclude_list);
// std::vector<std::vector<std::string>> parse_input_sections(const std::string& file_path);