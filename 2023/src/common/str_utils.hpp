#pragma once

#include <cstdint>
#include "short_types.hpp"

strv_vec split_string(std::string_view str, std::string_view delim)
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

int_vec map_stoi(const strv_vec& int_strings)
{
    int_vec out;
    for(const std::string_view& string : int_strings){ out.push_back(std::stoi(string.data())); }
    return out;
}

std::vector<uint64_t> map_stoull(const strv_vec& int_strings)
{
    std::vector<uint64_t> out;
    for(const std::string_view& string : int_strings){ out.push_back(std::stoull(string.data())); }
    return out;
}