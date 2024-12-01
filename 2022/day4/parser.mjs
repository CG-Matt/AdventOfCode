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
    .split('\n')
    .map(line =>
        line.split(',')
        .map(range =>
            {
                const [ start, end ] = range.split('-')
                return {
                    start: parseInt(start),
                    end: parseInt(end)
                }
            })
    )
}

function part_one()
{
    // Run code to solve part one of the problem
    let overlap_ctr = 0

    input().forEach(pair =>
    {
        const [ r1, r2 ] = pair
        const { r1_s, r1_e } = r1
        const { r2_s, r2_e } = r2

        if((r1_s >= r2_s) && (r1_e <= r2_e)){ overlap_ctr++ }
        else if((r2_s >= r1_s) && (r2_e <= r1_e)){ overlap_ctr++ }
    })

    console.log('Part One:', overlap_ctr)
}

function part_two()
{
    // Run code to solve part two of the problem
    let overlap_ctr = 0

    input().forEach(pair =>
    {
        const [ r1, r2 ] = pair
        const { r1_s, r1_e } = r1
        const { r2_s, r2_e } = r2

        if((r1_s >= r2_s) && (r1_s <= r2_e)){ overlap_ctr++ }
        else if((r1_e >= r2_s) && (r1_e <= r2_e)){ overlap_ctr++ }
        else if((r2_s >= r1_s) && (r2_s <= r1_e)){ overlap_ctr++ }
        else if((r2_e >= r1_s) && (r2_e <= r1_e)){ overlap_ctr++ }
    })

    console.log('Part Two:', overlap_ctr)
}

part_one()
part_two()