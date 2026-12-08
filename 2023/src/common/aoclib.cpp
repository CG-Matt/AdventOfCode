#include <cstdlib>
#include <filesystem>
#include "aoclib.hpp"
#include "file_parser.hpp"

namespace AoCLib
{
    static const char* _executable_path = nullptr;

    static int _day = 0;
    static std::filesystem::path _input_file_path = "input/day-";
}

void AoCLib::Setup(int day, int argc, char** argv)
{
    _executable_path = argv[0];

    _day = day;
    _input_file_path += std::to_string(day) + ".txt";

    for(int i = 1; i < argc; i++)
    {
        std::string_view argument = argv[i];

        if(argument == "-i" || argument == "--input")
        {
            if(i == argc - 1)
            {
                std::printf("Too few arguments, expected <file-path> after %s.\n", argv[i]);
                PrintUsage();
                exit(EXIT_FAILURE);
            }

            _input_file_path = argv[++i];
        }
        else if(argument == "--help")
        {
            PrintUsage();
            exit(EXIT_SUCCESS);
        }
        else
        {
            std::printf("Unknown argument: %s.\n", argv[i]);
            PrintUsage();
            exit(EXIT_FAILURE);
        }
    }
}

void AoCLib::PrintUsage()
{
    std::printf("Usage: %s [options]\n", _executable_path);
    std::printf("Options:\n");
    std::printf("  -i, --input <file-path>       Overrides the default input file path with the one provided.\n");
}

std::string AoCLib::Input::full()
{
    return read_input(_input_file_path.c_str());
}

std::vector<std::string> AoCLib::Input::asLines()
{
    return parse_input(_input_file_path);
}

std::vector<std::vector<char>> AoCLib::Input::asMatrix()
{
    return parse_input_matrix(_input_file_path);
}

std::string AoCLib::Input::uniqueCharacters(const std::string& exclude_list)
{
    return get_input_tokens(_input_file_path, exclude_list);
}

