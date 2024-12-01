import { readFileSync } from "fs"

// Allows to switch between test input and full input
// const raw_data = readFileSync("input.test.txt", { encoding: "utf-8" })
const raw_data = readFileSync("input.txt", { encoding: "utf-8" })

function input()
{
    // Parse input data and return new object to prevent interference between parts
    return raw_data
    .replace(/\r/g, '')
    .trim()
    .split('\n\n')
    .map(list => list.split('\n').map(value => parseInt(value)))
}

function sum_groups(groups)
{
    return groups
    .map(group => group.reduce((total, current) => total += current))
    .sort((a, b) => b - a)
}

function part_one()
{
    // Run code to solve part one of the problem
    const totals = sum_groups(input())
    console.log('Part One:', totals[0])
}

function part_two()
{
    // Run code to solve part two of the problem
    const totals = sum_groups(input())
    const [ one, two, three ] = totals
    console.log('Part Two:', one + two + three)
}

part_one()
part_two()