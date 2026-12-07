import { readFileSync } from "fs";

// Get all the user input from the cli args
const LAUNCH_DIR     = process.argv[1];
const DAY            = process.argv[2];
const INPUT_OVERRIDE = process.argv[3];

// Make sure the day is defined
if(DAY === undefined)
{
    console.error("No day to execute was specified.");
    show_usage();
    process.exit(1);
}

// Get path to solution file
const SOLUTION_FILE = LAUNCH_DIR + "/src/solutions/day-" + DAY + ".js";

// Get path to input file
let INPUT_FILE = LAUNCH_DIR + "/input/day-" + DAY + ".txt";

if(INPUT_OVERRIDE)
    INPUT_FILE = INPUT_OVERRIDE;

// Get input data
const INPUT = readFileSync(INPUT_FILE, { encoding: "utf-8" });

// Get solution functions to call
let { main, part_one, part_two } = await import(SOLUTION_FILE);

if(main === undefined && part_one == undefined && part_two === undefined)
{
    console.error(`Unable to locate either a 'main()' function or 'part_one()' and 'part_two()' in solution file.`);
    process.exit(1);
}

// Execution functions from solution file
console.log(` --- Day ${DAY} ---`);
if(main !== undefined)
{
    main(INPUT);
    process.exit(0);
}
if(part_one !== undefined)
{
    let result = part_one(INPUT);
    console.log(`Part one: ${result}`);
}
if(part_two !== undefined)
{
    let result = part_two(INPUT);
    console.log(`Part two: ${result}`);
}

function show_usage()
{
    console.log("Usage: node . day-number [input-override]");
    console.log("  - input-override      Path to alternative input file.");
}