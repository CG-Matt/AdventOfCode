import { readFileSync } from "fs"

// Allows to switch between test input and full input
const raw_data = readFileSync("input.test.txt", { encoding: "utf-8" })
// const raw_data = readFileSync("input.txt", { encoding: "utf-8" })

function input()
{
    // Parse input data and return new object to prevent interference between parts
    return raw_data
    .replace(/\r/g, '')
    .trim()
}

function part_one()
{
    // Run code to solve part one of the problem
}

function part_two()
{
    // Run code to solve part two of the problem
}

part_one()
part_two()