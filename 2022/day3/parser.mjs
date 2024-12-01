import { readFileSync } from "fs"

// Allows to switch between test input and full input
// const raw_data = readFileSync("input.test.txt", { encoding: "utf-8" })
const raw_data = readFileSync("input.txt", { encoding: "utf-8" })

const scoring = {}; 'abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ'.split('').forEach((char, idx) => { scoring[char] = idx + 1 })

class Bag
{
    pockets = []
    common = ''

    constructor(raw_bag)
    {
        const hbl = raw_bag.length / 2

        this.pockets = [ raw_bag.slice(0, hbl), raw_bag.slice(hbl) ]
        this.pockets[0].split('').forEach(char =>
        {
            if(this.pockets[1].includes(char)){ this.common = char }
        })
    }
}

function input()
{
    // Parse input data and return new object to prevent interference between parts
    return raw_data
    .replace(/\r/g, '')
    .trim()
    .split('\n')
}

function part_one()
{
    // Run code to solve part one of the problem
    const bags = input().map(raw_bag => new Bag(raw_bag))
    const total_score = bags.map(bag => scoring[bag.common]).reduce((c, t) => t += c)

    console.log(total_score)
}

function part_two()
{
    // Run code to solve part two of the problem
    const groups = []
    const current_group = []
    const bags = input()

    bags.forEach((bag, idx) =>
    {
        current_group.push(bag)
        if(idx % 3 == 2)
        {
            groups.push([...current_group])
            current_group.length = 0
        }
    })

    const badges = groups.map(group =>
    {
        const [ bag1, bag2, bag3 ] = group
        const chars = []
        let out = ''

        bag1.split('').forEach(char =>
        {
            if(bag2.includes(char)){ chars.push(char) } // Saves letters common between sack 0 and 1
        })
        chars.forEach(char =>
        {
            if(bag3.includes(char)){ out = char } // Sets output to letter common between all three sacks
        })

        return out
    })

    const total_score = badges.map(char => scoring[char]).reduce((c, t) => t += c)

    console.log(total_score)
}

part_one()
part_two()