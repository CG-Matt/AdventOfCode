import { readdirSync, mkdirSync, readFileSync, writeFileSync } from "fs"

const DAY = process.argv[2]
const all_days = readdirSync("./").filter(file => !file.includes("."))
const PATH = `./day${DAY}`

if(all_days.includes(`day${DAY}`)) 
{
    console.log(`Day ${DAY} already exists`)
    process.exit(0)
}

const parser = readFileSync("template.mjs", { encoding: "utf-8" })

mkdirSync(PATH)

writeFileSync(`${PATH}/input.txt`, "", { encoding: "utf-8" })
writeFileSync(`${PATH}/input.test.txt`, "", { encoding: "utf-8" })
writeFileSync(`${PATH}/parser.mjs`, parser, { encoding: "utf-8" })