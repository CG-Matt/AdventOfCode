import { readFileSync } from "fs"

const raw_data = readFileSync("input.txt", { encoding: "utf-8" })

const raw_rucksacks = raw_data.split("\n")

const rucksacks = raw_rucksacks.map(rucksack =>
{
    const out =
    {
        raw: rucksack,
        compartment_1: "",
        compartment_2: "",
        common: ""
    }

    out.compartment_1 = rucksack.slice(0, rucksack.length / 2)
    out.compartment_2 = rucksack.slice(rucksack.length / 2)

    out.compartment_1.split("").forEach(letter =>
    {
        if(out.compartment_2.includes(letter)){ out.common = letter }
    })

    return out
})

const common_letters = rucksacks.map(rucksack => rucksack.common)
const scoring = {}; "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ".split("").forEach((char, idx) => { scoring[char] = idx + 1 })
const total_score = common_letters.map(letter => scoring[letter]).reduce((current, total) => total += current) // part 1

const groups = []

for(let i = 0; i < rucksacks.length; i += 3)
{
    groups.push([rucksacks[i].raw, rucksacks[i+1].raw, rucksacks[i+2].raw])
}

const badges = groups.map(group =>
{
    let out = ""
    let chars = []
    group[0].split("").forEach(letter =>
    {
        if(group[1].includes(letter)){ chars.push(letter) } // Saves letters common between sack 0 and 1
    })
    chars.forEach(letter =>
    {
        if(group[2].includes(letter)){ out = letter } // Sets output to letter common between all three sacks
    })
    return out
})

const badges_score = badges.map(letter => scoring[letter]).reduce((current, total) => total += current) // Part 2

console.log(badges_score)