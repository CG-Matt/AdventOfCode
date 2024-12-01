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

struct Node
{
    std::string name;
    std::string left;
    std::string right;
};

enum ParseState
{
    GET_NAME = 0,
    GET_LEFT,
    GET_RIGHT
};

size_t g_instruction_pointer = 0;
std::string global_instruction_list;

char NextInstruction()
{
    if(!global_instruction_list[g_instruction_pointer])
        g_instruction_pointer = 0;
    return global_instruction_list[g_instruction_pointer++];
}

void InstructionsReset(){ g_instruction_pointer = 0; }

bool AllNodesFinished(const std::vector<Node*>& active_nodes)
{
    for(const Node* node : active_nodes)
        if(node->name.back() != 'Z') return false;
    return true;
}

std::vector<size_t> FindPrimeFactors(size_t number)
{
    std::vector<size_t> prime_factors;

    bool is_prime;

    /* Find all Prime factors */
    for(size_t i = 2; i <= number; i++)
    {
        /* Check 'i' for factor of num */
        if(!(number % i))
        {
            /* Check 'i' for Prime */
            is_prime = true;
            for(size_t j = 2; j <= i/2; j++)
            {
                if(!(i % j))
                {
                    is_prime = false;
                    break;
                }
            }

            /* If 'i' is Prime number and factor of num */
            if(is_prime)
                prime_factors.push_back(i);
        }
    }

    return prime_factors;
}

void part_one()
{
    using std::string, std::vector, std::string_view;

    // string contents = read_input("./day8/input_test.txt");
    string contents = read_input("./day8/input_main.txt");
    strv_vec s_contents = split_string(contents, "\n\n");

    global_instruction_list = s_contents[0];

    strv_vec waypoint_lines = split_string(s_contents[1], "\n");

    vector<Node> nodes;
    size_t start_node_index = 0;

    // Parse the waypoints into nodes
    for(string_view line : waypoint_lines)
    {
        Node node;
        ParseState state = ParseState::GET_NAME;
        for(char ch : line)
        {
            if(ch == ' ' || ch == '(' || ch == ')') continue;

            if(ch == '='){ state = ParseState::GET_LEFT; continue; }
            if(ch == ','){ state = ParseState::GET_RIGHT; continue; }

            switch(state)
            {
                case ParseState::GET_NAME:
                    node.name += ch;
                    break;
                case ParseState::GET_LEFT:
                    node.left += ch;
                    break;
                case ParseState::GET_RIGHT:
                    node.right += ch;
                    break;
            }
        }
        if(node.name == "AAA") start_node_index = nodes.size();
        nodes.push_back(node);
    }

    size_t steps = 0;
    Node& current_node = nodes[start_node_index];

    // Traverse the nodes keeping track of steps
    while(current_node.name != "ZZZ")
    {
        vector<Node>::iterator it;
        if(NextInstruction() == 'R')
        {
            it = std::find_if(nodes.begin(), nodes.end(), [&current_node](Node node){ return node.name == current_node.right; });
        }
        else // NextInstruction == 'L'
        {
            it = std::find_if(nodes.begin(), nodes.end(), [&current_node](Node node){ return node.name == current_node.left; });
        }
        current_node = nodes[it - nodes.begin()];
        steps++;
    }

    printf("%lu\n", steps);
}

void part_two()
{
    using std::string, std::vector, std::string_view;

    // string contents = read_input("./day8/input_test_2.txt");
    string contents = read_input("./day8/input_main.txt");
    strv_vec s_contents = split_string(contents, "\n\n");

    global_instruction_list = s_contents[0];

    strv_vec waypoint_lines = split_string(s_contents[1], "\n");

    vector<Node> nodes;
    vector<size_t> start_node_idxs;

    // Parse the waypoints into nodes
    for(string_view line : waypoint_lines)
    {
        Node node;
        ParseState state = ParseState::GET_NAME;
        for(char ch : line)
        {
            if(ch == ' ' || ch == '(' || ch == ')') continue;

            if(ch == '='){ state = ParseState::GET_LEFT; continue; }
            if(ch == ','){ state = ParseState::GET_RIGHT; continue; }

            switch(state)
            {
                case ParseState::GET_NAME:
                    node.name += ch;
                    break;
                case ParseState::GET_LEFT:
                    node.left += ch;
                    break;
                case ParseState::GET_RIGHT:
                    node.right += ch;
                    break;
            }
        }
        if(node.name.back() == 'A') start_node_idxs.push_back(nodes.size());
        nodes.push_back(node);

        // printf("Node: %s, left: %s, right: %s\n", node.name.data(), node.left.data(), node.right.data());
    }

    vector<Node*> current_nodes;
    vector<size_t> steps_list;
    for(size_t idx : start_node_idxs) current_nodes.push_back(&nodes[idx]);
    for(size_t idx : start_node_idxs) steps_list.push_back(0);

    // printf("Finding solution for %lu nodes.\n", current_nodes.size());
    // std::cout.flush();

    // Traverse the nodes keeping track of steps
    for(size_t i = 0; i < current_nodes.size(); i++)
    {
        InstructionsReset();
        while(current_nodes[i]->name.back() != 'Z')
        {
            Node* node = current_nodes[i];
            vector<Node>::iterator it;
            if(NextInstruction() == 'R')
                it = std::find_if(nodes.begin(), nodes.end(), [node](Node s_node){ return s_node.name == node->right; });
            else // NextInstruction == 'L'
                it = std::find_if(nodes.begin(), nodes.end(), [node](Node s_node){ return s_node.name == node->left; });
            current_nodes[i] = &nodes[it - nodes.begin()];
            steps_list[i]++;
        }
    }

    // for(size_t i = 0; i < steps_list.size(); i++)
    //     printf("Node %lu took %lu steps to finish.\n", i + 1, steps_list[i]);

    std::unordered_set<size_t> all_factors;

    // Get all common factors between the steps
    for(size_t step : steps_list)
    {
        vector<size_t> prime_factors = FindPrimeFactors(step);
        for(size_t factor : prime_factors)
            all_factors.insert(factor);
    }

    size_t steps = 1;

    // Calculate the number of steps by multiplying all the prime factors
    for(size_t factor : all_factors)
    {
        steps *= factor;
    }

    printf("%lu\n", steps);
}

int main()
{
    std::cout << "Part 1: ";
    part_one();
    std::cout << "Part 2: ";
    part_two();

    return 0;
}
