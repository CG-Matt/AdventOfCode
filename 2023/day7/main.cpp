#include <stdio.h>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include <unordered_map>
#include <file_parser.h>
#include <short_types.h>
#include <str_utils.h>

enum HandType : uint8_t
{
    HIGH_CARD = 1,
    ONE_PAIR,
    TWO_PAIRS,
    THREE_OF_A_KIND,
    FULL_HOUSE,
    FOUR_OF_A_KIND,
    FIVE_OF_A_KIND
};

static const std::unordered_map<char, uint8_t> card_to_value =
{
    { '2', 2 },  { '3', 3 },  { '4', 4 },  { '5', 5 }, { '6', 6 },
    { '7', 7 },  { '8', 8 },  { '9', 9 },  { 'T', 10 },
    { 'J', 11 }, { 'Q', 12 }, { 'K', 13 }, { 'A', 14 }
};

static const std::unordered_map<char, uint8_t> card_to_value_new =
{
    { '2', 2 }, { '3', 3 },  { '4', 4 },  { '5', 5 }, { '6', 6 },
    { '7', 7 }, { '8', 8 },  { '9', 9 },  { 'T', 10 },
    { 'J', 1 }, { 'Q', 12 }, { 'K', 13 }, { 'A', 14 }
};

static const std::string card_labels = "23456789TQKA";

struct Hand
{
    std::string cards;
    HandType type = static_cast<HandType>(0U);
    size_t bid;
};

struct Card
{
    char label;
    uint8_t count;
};

void AddCard(std::vector<Card>& card_counter, char card)
{
    for(Card& s_card : card_counter)
        if(s_card.label == card) { s_card.count++; return; }

    card_counter.push_back(Card{ .label = card, .count = 1 });
}

/* Same as GetHandType but takes in a pre-counted ```card_counter``` */
HandType pc_GetHandType(const std::vector<Card>& card_counter)
{
    HandType hand_type = static_cast<HandType>(0);
    size_t two_card_counter = 0;

    for(Card card : card_counter)
    {
        if(card_counter.size() == 5){ hand_type = HandType::HIGH_CARD; break; }
        if(card.count == 5){ hand_type = HandType::FIVE_OF_A_KIND; break; }
        if(card.count == 4){ hand_type = HandType::FOUR_OF_A_KIND; break; }
        if(card.count == 3 && card_counter.size() == 2)
        {
            hand_type = HandType::FULL_HOUSE;
            break;
        }
        if(card.count == 3 && card_counter.size() == 3)
        {
            hand_type = HandType::THREE_OF_A_KIND;
            break;
        }
        if(card.count == 2) two_card_counter++;
    }
    if(static_cast<uint8_t>(hand_type))
        return hand_type;
    
    if(two_card_counter == 2) hand_type = HandType::TWO_PAIRS;
    if(two_card_counter == 1) hand_type = HandType::ONE_PAIR;

    if(static_cast<uint8_t>(hand_type))
        return hand_type;

    printf("WARN: Hand is of type NULL\n");
    return hand_type;
}

/* Same as GetHandType but takes in an external ```card_counter``` */
HandType ec_GetHandType(std::vector<Card>& card_counter, std::string_view cards)
{
    for(char card : cards) AddCard(card_counter, card);
    return pc_GetHandType(card_counter);
}

std::vector<Card> g_card_counter;

HandType GetHandType(std::string_view cards)
{
    g_card_counter.clear();
    return ec_GetHandType(g_card_counter, cards);
}

/* Takes in an array as an argument and returns a sorted version of that array */
std::vector<Hand> InsertionSort(const std::vector<Hand>& source, const std::unordered_map<char, uint8_t>& card_values)
{
    std::vector<Hand> sorted_hands;
    // Rank the hands using insertion sort
    // Higher rank is better
    for(const Hand& hand : source)
    {
        if(sorted_hands.empty())
        {
            sorted_hands.push_back(hand);
            continue;
        }
        
        size_t old_size = sorted_hands.size();

        for(size_t hand_index = 0; hand_index < sorted_hands.size(); hand_index++)
        {
            if(hand.type < sorted_hands[hand_index].type)
            {
                sorted_hands.insert(sorted_hands.begin() + hand_index, hand);
                break;
            }
            if(hand.type == sorted_hands[hand_index].type)
            {
                bool goto_next = false;
                for(size_t card_index = 0; card_index < hand.cards.size(); card_index++)
                {
                    if(hand.cards[card_index] == sorted_hands[hand_index].cards[card_index]) continue;
                    if(card_values.at(hand.cards[card_index]) < card_values.at(sorted_hands[hand_index].cards[card_index]))
                    {
                        sorted_hands.insert(sorted_hands.begin() + hand_index, hand);
                    }
                    else
                    {
                        if(hand.type < sorted_hands[hand_index + 1].type)
                            sorted_hands.insert(sorted_hands.begin() + hand_index + 1, hand);
                        else
                            goto_next = true;
                    }
                    break;
                }
                if(!goto_next)
                    break;
            }
        }

        if(old_size == sorted_hands.size())
            sorted_hands.push_back(hand);
    }

    return sorted_hands;
}

void AddCardsJoker(std::vector<Card>& card_counter, std::string_view cards)
{
    std::vector<size_t> joker_positions;
    std::vector<size_t> non_joker_positions;
    // Gets the positions of all the jokers
    for(size_t i = 0; i < cards.size(); i++)
    {
        if(cards[i] == 'J') joker_positions.push_back(i);
        else non_joker_positions.push_back(i);
    }

    if(joker_positions.empty())
    {
        for(char card : cards)
            AddCard(card_counter, card);
        return;
    }

    std::string test_cards(cards, 0, cards.length());
    std::string best_cards(test_cards);
    HandType best_type = HandType::HIGH_CARD;

    switch(joker_positions.size())
    {
        case 1:
            for(size_t i = 0; i < card_labels.size(); i++)
            {
                test_cards[joker_positions[0]] = card_labels[i]; // Set the joker to another card value

                HandType new_hand_type = GetHandType(test_cards);
                if(new_hand_type <= best_type) continue;

                best_type = new_hand_type;
                best_cards = test_cards;
            }
            break;

        case 2:
            for(size_t i = 0; i < card_labels.size(); i++)
            {
                for(size_t j = 0; j < card_labels.size(); j++)
                {
                    test_cards[joker_positions[0]] = card_labels[i]; // Set the joker to another card value
                    test_cards[joker_positions[1]] = card_labels[j];

                    HandType new_hand_type = GetHandType(test_cards);
                    if(new_hand_type <= best_type) continue;

                    best_type = new_hand_type;
                    best_cards = test_cards;
                }
            }
            break;

        case 3:
        case 4:
            for(size_t card_index : joker_positions) best_cards[card_index] = cards[non_joker_positions[0]];
            break;

        case 5:
            best_cards = "AAAAA";
            break;
    }

    for(char card : best_cards)
        AddCard(card_counter, card);
}

void part_one()
{
    using std::string, std::vector, std::string_view;

    // str_vec lines = parse_input("./day7/input_test.txt");
    str_vec lines = parse_input("./day7/input_main.txt");

    vector<Hand> hands;
    vector<Card> card_counter;

    hands.reserve(lines.size());

    for(string& line : lines)
    {
        strv_vec tokens = split_string(line, " ");
        hands.emplace_back(Hand{ .cards = string(tokens.at(0), 0, tokens.at(0).length()), .bid = std::stoul(tokens.at(1).data()) });
        hands.back().type = ec_GetHandType(card_counter, hands.back().cards);
        card_counter.clear();
    }

    vector<Hand> sorted_hands = InsertionSort(hands, card_to_value);

    size_t winnings = 0;

    for(size_t i = 0; i < sorted_hands.size(); i++)
        winnings += sorted_hands[i].bid * (i + 1);

    printf("%lu\n", winnings);
}

void part_two()
{
    using std::string, std::vector, std::string_view;

    // str_vec lines = parse_input("./day7/input_test.txt");
    str_vec lines = parse_input("./day7/input_main.txt");

    vector<Hand> hands;
    vector<Card> card_counter;

    hands.reserve(lines.size());

    for(string& line : lines)
    {
        strv_vec tokens = split_string(line, " ");
        hands.emplace_back(Hand{ .cards = string(tokens.at(0), 0, tokens.at(0).length()), .bid = std::stoul(tokens.at(1).data()) });
        AddCardsJoker(card_counter, hands.back().cards);
        hands.back().type = pc_GetHandType(card_counter);
        card_counter.clear();
    }

    vector<Hand> sorted_hands = InsertionSort(hands, card_to_value_new);

    size_t winnings = 0;

    for(size_t i = 0; i < sorted_hands.size(); i++)
        winnings += sorted_hands[i].bid * (i + 1);

    printf("%lu\n", winnings);
}

int main()
{
    std::cout << "Part 1: ";
    part_one();
    std::cout << "Part 2: ";
    part_two();

    return 0;
}