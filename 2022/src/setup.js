import { existsSync, mkdirSync, readFileSync, writeFileSync } from "fs"

const DAY = process.argv[2]

if(!/^[1-9]\d*$/.test(DAY ?? ""))
{
    console.error("Usage: npm run setup -- <day-number>")
    process.exit(1)
}

const input = `input/day-${DAY}.txt`
const sample = `input/day-${DAY}.test.txt`
const solution = `src/solutions/day-${DAY}.js`

if(existsSync(solution))
{
    console.log(`Day ${DAY} already exists`)
    process.exit(0)
}

const template = readFileSync("src/template.js", "utf-8")

mkdirSync("input", { recursive: true })
mkdirSync("src/solutions", { recursive: true })

if(!existsSync(input)){ writeFileSync(input, "", { flag: "wx" }) }
if(!existsSync(sample)){ writeFileSync(sample, "", { flag: "wx" }) }
writeFileSync(solution, template, { flag: "wx" })
