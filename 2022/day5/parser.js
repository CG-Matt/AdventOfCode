import { readFileSync } from "fs"

const raw_data = readFileSync("input.txt", { encoding: "utf-8" })
const lines = raw_data.split("\n")

const STACK_WIDTH = 9

const config = lines.slice(0, 8)
const instructions = lines.slice(10)
const ship = [...Array(STACK_WIDTH)].map(stack => Array())

config.forEach(line =>
{
    for(let i = 0; i < STACK_WIDTH; i++)
    {
        if(line.charAt(1+(i*4)) === " ") continue 
        else { ship[i].push(line.charAt(1+(i*4))) }
        
    }
})
ship.forEach(stack => stack.reverse())

const parsed_instructions = instructions.map(instruction =>
    instruction.split(" ")
    .map(word => parseInt(word))
    .filter(word => !isNaN(word))
).map(instruction =>
{
    return {
        count: instruction[0],
        from: instruction[1],
        to: instruction[2]
    }
})

parsed_instructions.forEach(instruction =>
{
    let stack = []
    const { count, from, to } = instruction

    for(let i = 0; i < count; i++)
    {
        stack.push(ship[from-1].pop())
    }

    stack.reverse()

    stack.map(item => {ship[to-1].push(item)})
})

console.log(ship.map(stack => stack[stack.length-1]).join(""))