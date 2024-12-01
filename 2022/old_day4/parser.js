import { readFileSync } from "fs"

const raw_data = readFileSync("input.txt", { encoding: "utf-8" })

const lines = raw_data.split("\n")

const range_pairs = lines.map(line => line.split(","))

const parsed_range_pairs = range_pairs.map(range_pair => range_pair.map(range => { const [start, end] = range.split("-"); return { start: parseInt(start), end: parseInt(end) }}))

let overlap_count = 0

parsed_range_pairs.forEach(pair =>
{
    const [ range_one, range_two ] = pair

    const { start: r1_start, end: r1_end } = range_one
    const { start: r2_start, end: r2_end } = range_two

    // if((r1_start >= r2_start) && (r1_end <= r2_end)){ overlap_count++ }
    // else if((r2_start >= r1_start) && (r2_end <= r1_end)){ overlap_count++ }

    if((r1_start >= r2_start) && (r1_start <= r2_end)){ overlap_count++ }
    else if((r1_end >= r2_start) && (r1_end <= r2_end)){ overlap_count++ }
    else if((r2_start >= r1_start) && (r2_start <= r1_end)){ overlap_count++ }
    else if((r2_end >= r1_start) && (r2_end <= r1_end)){ overlap_count++ }

}) // Part 1


console.log(overlap_count)