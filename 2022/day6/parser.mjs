import { readFileSync } from "fs"

const raw_data = readFileSync("input.txt", { encoding: "utf-8" })
const char_array = raw_data.split("")
const LENGTH = 14
const cursor = []
let counter = 0

for(let i = 0; i < LENGTH; i++)
{
    cursor.push(char_array.shift())
    counter++
}

const length = char_array.length

for(let i = 0; i < length; i++)
{
    if(cursor.length === new Set(cursor).size){ break }
    else
    {
        cursor.shift()
        cursor.push(char_array.shift())
        counter++
    }
}

console.log(counter)