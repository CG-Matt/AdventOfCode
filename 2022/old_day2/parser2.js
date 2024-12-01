import { readFileSync } from "fs"

const raw_data = readFileSync("input.txt", { encoding: "utf-8" })
const rounds = raw_data.split("\n").map(raw_in => raw_in.split(" "))
const options =
{
    ROCK: "ROCK",
    PAPER: "PAPER",
    SCISSORS: "SCISSORS",
    LOSE: "LOSE",
    DRAW: "DRAW",
    WIN: "WIN"
}

const win =
{
    ROCK: "PAPER",
    PAPER: "SCISSORS",
    SCISSORS: "ROCK"
}

const lose =
{
    ROCK: "SCISSORS",
    PAPER: "ROCK",
    SCISSORS: "PAPER"
}

function parse(round)
{
    return round.map(player =>
    {
        switch(player)
        {
            case "A": return options.ROCK
            case "B": return options.PAPER
            case "C": return options.SCISSORS
            case "X": return options.LOSE
            case "Y": return options.DRAW
            case "Z": return options.WIN
        }
    })
}

const parsed_rounds = rounds.map(round =>
{
    const { ROCK, PAPER, SCISSORS, LOSE, DRAW, WIN } = options
    const parsed = parse(round)

    const out =
    { 
        raw: round,
        parsed: parsed,
        self: "",
        opponent: parsed[0],
        outcome: parsed[1],
        score: 0,
        fromWin: 0,
        fromOption: 0,

        sum(){ this.score = this.fromWin + this.fromOption },
        draw(){ this.fromWin = 3 },
        win(){ this.fromWin = 6 },
        opt(option){ this.fromOption = option }
    }

    switch(out.opponent)
    {
        case ROCK:
            switch(out.outcome)
            {
                case LOSE: out.self = lose.ROCK; break;
                case DRAW: out.self = ROCK; break;
                case WIN: out.self = win.ROCK; break;
            }
            break;

        case PAPER:
            switch(out.outcome)
            {
                case LOSE: out.self = lose.PAPER; break;
                case DRAW: out.self = PAPER; break;
                case WIN: out.self = win.PAPER; break;
            }
            break;

        case SCISSORS:
            switch(out.outcome)
            {
                case LOSE: out.self = lose.SCISSORS; break;
                case DRAW: out.self = SCISSORS; break;
                case WIN: out.self = win.SCISSORS; break;
            }
            break;
    }

    switch(out.self)
    {
        case ROCK:
            out.opt(1)
            switch(out.opponent)
            {
                case ROCK: out.draw(); break;
                case SCISSORS: out.win(); break;
            }
            break;

        case PAPER:
            out.opt(2)
            switch(out.opponent)
            {
                case ROCK: out.win(); break;
                case PAPER: out.draw(); break;
            }
            break;

        case SCISSORS:
            out.opt(3)
            switch(out.opponent)
            {
                case PAPER: out.win(); break;
                case SCISSORS: out.draw(); break;
            }
            break;
    }

    out.sum()

    return out
})

const total_points = parsed_rounds.map(round => round.score).reduce((total, current) => total += current)
console.log(total_points)

// console.log(parsed_rounds)