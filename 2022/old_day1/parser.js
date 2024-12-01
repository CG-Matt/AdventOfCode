import { readFileSync } from "fs"

const raw_data = readFileSync('input.txt', {encoding: "utf-8"})
const lines = raw_data.split("\n")

let counter = 0
const indexed_lines = lines.map(line =>
{
    if(line.length > 0) { return { data: parseInt(line), index: counter } }
    else { counter++; return undefined }
}).filter(line => line !== undefined)

let groups = []

for(let i = 0; i < counter; i++)
{
    groups.push(indexed_lines.filter(line => line.index === i).map(line => line.data))
}

let totals = groups.map(group => group.reduce((total, current) => total += current)).sort((a, b) => { return b - a })

console.log(totals[0]+totals[1]+totals[2])