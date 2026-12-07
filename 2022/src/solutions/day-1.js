function input(input_data)
{
    // Parse input data and return new object to prevent interference between parts
    return input_data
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

export function part_one(input_data)
{
    // Run code to solve part one of the problem
    const totals = sum_groups(input(input_data))
    return totals[0]
}

export function part_two(input_data)
{
    // Run code to solve part two of the problem
    const totals = sum_groups(input(input_data))
    const [ one, two, three ] = totals
    return one + two + three
}