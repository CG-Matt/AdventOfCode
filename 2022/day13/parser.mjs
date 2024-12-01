import { readFileSync, writeFileSync } from "fs"

// const raw_data = readFileSync("input.txt.test", { encoding: "utf-8" })
const raw_data = readFileSync("input.txt", { encoding: "utf-8" })
const raw_lines = raw_data.split("\n\n")

const packet_groups = raw_lines.map(line =>
{
    const [one, two] = line.split("\n")
    return {left: JSON.parse(one), right: JSON.parse(two)}
})

const INT = "number"
const OBJ = "object"

function compare(pair, out) // Returns true if in order otherwise false
{
    const { left, right } = pair
    const type_left = typeof left
    const type_right = typeof right

    if(type_left === INT && type_right === INT)
    {
        if(left > right){ out.result = false }
        if(left < right){ out.result = true }
    }
    else if(type_left === OBJ && type_right === OBJ)
    {
        const max_length = Math.max(left.length, right.length)
        let idx = 0
        while(idx < max_length)
        {
            const arr_left = left[idx]
            const arr_right = right[idx]

            if(arr_left && !arr_right){ out.result = false; break }
            if(!arr_left && arr_right){ out.result = true; break }

            compare({ left: arr_left, right: arr_right }, out)

            idx++

            if(out.result !== undefined){ break }
        }
    }
    else if(type_left === INT && type_right === OBJ)
    {
        compare({ left: [ left ], right: right }, out)
    }
    else if(type_left === OBJ && type_right === INT)
    {
        compare({ left: left, right: [ right ] }, out)
    }
}

const compared_groups = packet_groups.map(group =>
{
    const result = {}
    compare(group, result)
    return result
})

console.log(compared_groups)

const part_1_out = compared_groups.map((out, idx) =>
{
    if(out.result){ return idx + 1 }
}).filter(out => out).reduce((total, current) => total += current)

// console.log(part_1_out)