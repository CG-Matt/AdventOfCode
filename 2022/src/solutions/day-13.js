const INT = "number"
const OBJ = "object"

// When comparing two values, the first value is called left and the second value is called right. Then:

//     If both values are integers, the lower integer should come first. If the left integer is lower than the right integer, the inputs are in the right order. If the left integer is higher than the right integer, the inputs are not in the right order. Otherwise, the inputs are the same integer; continue checking the next part of the input.
//     If both values are lists, compare the first value of each list, then the second value, and so on. If the left list runs out of items first, the inputs are in the right order. If the right list runs out of items first, the inputs are not in the right order. If the lists are the same length and no comparison makes a decision about the order, continue checking the next part of the input.
//     If exactly one value is an integer, convert the integer to a list which contains that integer as its only value, then retry the comparison. For example, if comparing [0,0,0] and 2, convert the right value to [2] (a list containing 2); the result is then found by instead comparing [0,0,0] and [2].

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

export function part_one(input_data)
{
    const raw_lines = input_data.split("\n\n")

    const packet_groups = raw_lines.map(line =>
    {
        const [one, two] = line.split("\n")
        return {left: JSON.parse(one), right: JSON.parse(two)}
    })

    const compared_groups = packet_groups.map(group =>
    {
        const result = {}
        compare(group, result)
        return result
    })

    const part_1_out = compared_groups.map((out, idx) =>
    {
        if(out.result){ return idx + 1 }
    }).filter(out => out).reduce((total, current) => total += current)

    return part_1_out
}
