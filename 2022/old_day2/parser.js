import { readFileSync } from "fs"

const raw_data = readFileSync("input.txt", { encoding: "utf-8" })
const rounds = raw_data.split("\n").map(raw_in => raw_in.split(" "))
const options =
{
    ROCK: "ROCK",
    PAPER: "PAPER",
    SCISSORS: "SCISSORS"
}

function parse(round)
{
    return round.map(player =>
    {
        switch(player)
        {
            case "A":
            case "X":
                return options.ROCK

            case "B":
            case "Y":
                return options.PAPER

            case "C":
            case "Z":
                return options.SCISSORS
        }
    })
}

const parsed_rounds = rounds.map(round =>
{
    const { ROCK, PAPER, SCISSORS } = options
    const parsed = parse(round)

    const out =
    { 
        raw: round,
        parsed: parsed,
        self: parsed[1],
        opponent: parsed[0],
        score: 0,
        fromWin: 0,
        fromOption: 0,

        sum(){ this.score = this.fromWin + this.fromOption },
        draw(){ this.fromWin = 3 },
        win(){ this.fromWin = 6 },
        opt(option){ this.fromOption = option }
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

    if(out.score > 9){return undefined}
    return out
})

const total_points = parsed_rounds.map(round => round.score).reduce((total, current) => total += current)

console.log(total_points)