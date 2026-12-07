function input(input_data)
{
    // Parse input data and return new object to prevent interference between parts
    return input_data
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

export function part_one(input_data)
{
    // Run code to solve part one of the problem
    let overlap_ctr = 0

    input(input_data).forEach(pair =>
    {
        const [ r1, r2 ] = pair
        const { start: r1_s, end: r1_e } = r1
        const { start: r2_s, end: r2_e } = r2

        if((r1_s >= r2_s) && (r1_e <= r2_e)){ overlap_ctr++ }
        else if((r2_s >= r1_s) && (r2_e <= r1_e)){ overlap_ctr++ }
    })

    return overlap_ctr
}

export function part_two(input_data)
{
    // Run code to solve part two of the problem
    let overlap_ctr = 0

    input(input_data).forEach(pair =>
    {
        const [ r1, r2 ] = pair
        const { start: r1_s, end: r1_e } = r1
        const { start: r2_s, end: r2_e } = r2

        if((r1_s >= r2_s) && (r1_s <= r2_e)){ overlap_ctr++ }
        else if((r1_e >= r2_s) && (r1_e <= r2_e)){ overlap_ctr++ }
        else if((r2_s >= r1_s) && (r2_s <= r1_e)){ overlap_ctr++ }
        else if((r2_e >= r1_s) && (r2_e <= r1_e)){ overlap_ctr++ }
    })

    return overlap_ctr
}