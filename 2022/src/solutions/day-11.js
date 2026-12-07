function run(input_data, rounds, divide_worry)
{
    const lines = input_data.split("\n")

    let counter = 0
    const indexed_lines = lines.map(line => {
        if(line.length > 0){ return {  index: counter, data: line } }
        else { counter++ }
    }).filter(line => line !== undefined)

    const monkeys = []

    for (let i = 0; i <= counter; i++) {
        monkeys.push(indexed_lines.filter(line => line.index === i).map(line => line.data.trim()))
    }

    const parsed_monkeys = monkeys.map(monkey =>
    {
        const out =
        {
            number: "",
            items: [],
            items_inspected: 0,
            transform: "",
            divider: 0,
            pass_index: 0,
            fail_index: 0,
            pass_target: {},
            fail_target: {}
        }

        monkey.forEach(line =>
        {
            if(line.startsWith("Monkey")){ out.number = parseInt(line.split(" ")[1].charAt(0)) }
            if(line.startsWith("Starting items:")){ out.items = line.split(":")[1].trim().split(", ").map(item => parseInt(item)) }
            if(line.startsWith("Operation:")) {
                const transform = line.split(":")[1].trim().split("=")[1].trim().split(" ").map(token => {
                    if(!isNaN(parseInt(token))) {
                        return parseInt(token)
                    }
                    else
                    {
                        return token
                    }
                })
                out.transform = { var_1: transform[0], operator: transform[1], var_2: transform[2] }
            }
            if(line.startsWith("Test:")){ out.divider = parseInt(line.split(" ")[3]) }
            if(line.startsWith("If true:")){ out.pass_index = parseInt(line.split(" ")[5]) }
            if(line.startsWith("If false:")){ out.fail_index = parseInt(line.split(" ")[5]) }
        })

        return out
    })

    parsed_monkeys.forEach(monkey =>
    {
        monkey.pass_target = parsed_monkeys.find(s_monkey => s_monkey.number === monkey.pass_index)
        monkey.fail_target = parsed_monkeys.find(s_monkey => s_monkey.number === monkey.fail_index)
    })

    for(let i = 0; i < rounds; i++)
    {
        parsed_monkeys.forEach(monkey =>
        {
            const { items, transform } = monkey
            const { operator, var_2 } = transform
            const reducer = parsed_monkeys.map(s_monkey => s_monkey.divider).reduce((total, current) => total * current)
        
            while(items.length)
            {
                const item = items.shift()
                let new_worry, mutator;
            
                if(typeof var_2 === "string"){ mutator = item } else { mutator = var_2 }

                switch(operator)
                {
                    case "+":
                        new_worry = item + mutator
                        break;

                    case "*":
                        new_worry = item * mutator
                        break;
                }

                if(divide_worry)
                {
                    new_worry /= 3 // PART 1
                    new_worry = Math.floor(new_worry) // PART 1
                }
                else
                {
                    new_worry = new_worry % reducer // PART 2
                }

                if(new_worry % monkey.divider == 0){ monkey.pass_target.items.push(new_worry) }
                else{ monkey.fail_target.items.push(new_worry) }
                monkey.items_inspected++
            }
        })
    }

    // console.log(parsed_monkeys.map(monkey => { delete monkey.pass_target; delete monkey.fail_target; return monkey }))
    // console.log(parsed_monkeys.map(monkey => monkey.items_inspected))
    return parsed_monkeys.map(monkey => monkey.items_inspected).sort((a, b) => b - a)[0] * parsed_monkeys.map(monkey => monkey.items_inspected).sort((a, b) => b - a)[1]
}

export function part_one(input_data)
{
    return run(input_data, 20, true)
}

export function part_two(input_data)
{
    return run(input_data, 10_000, false)
}
