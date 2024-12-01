import { readFileSync } from "fs"

// NOT FINISHED

// Allows to switch between test input and full input
// const raw_data = readFileSync("input.test.txt", { encoding: "utf-8" })
const raw_data = readFileSync("input.txt", { encoding: "utf-8" })

const options =
{
    ROCK: 'ROCK',
    PAPER: 'PAPER',
    SCISSORS: 'SCISSORS',

    LOSE: 'LOSE',
    DRAW: 'DRAW',
    WIN: 'WIN'
}

options.A = options.X = options.ROCK
options.B = options.Y = options.PAPER
options.C = options.Z = options.SCISSORS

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

class Round
{
    score = 0
    from_win = 0
    from_option = 0

    constructor(raw_round)
    {
        const [ opponent, self ] = raw_round.map(input => options[input])
        this.self = self
        this.opponent = opponent
    }

    #sum(){ this.score = this.from_win + this.from_option }
    #draw(){ this.from_win = 3 }
    #win(){ this.from_win = 6 }
    #opt(option){ this.from_option = option }

    play()
    {
        const { ROCK, PAPER, SCISSORS } = options

        switch(this.self)
        {
            case ROCK:
                this.#opt(1)
                switch(this.opponent)
                {
                    case SCISSORS: this.#win(); break
                    case ROCK: this.#draw(); break
                }
                break

            case PAPER:
                this.#opt(2)
                switch(this.opponent)
                {
                    case ROCK: this.#win(); break
                    case PAPER: this.#draw(); break
                }
                break

            case SCISSORS:
                this.#opt(3)
                switch(this.opponent)
                {
                    case PAPER: this.#win(); break
                    case SCISSORS: this.#draw(); break
                }
                break
        }

        this.#sum()

        return this
    }
}

function input()
{
    // Parse input data and return new object to prevent interference between parts
    return raw_data
    .replace(/\r/g, '')
    .trim()
    .split('\n')
    .map(raw => raw.split(' '))
}

function part_one()
{
    // Run code to solve part one of the problem
    const parsed_rounds = input().map(raw_round => new Round(raw_round).play())
    const total_points = parsed_rounds
    .map(round => round.score)
    .reduce((t, c) => t += c)

    console.log(total_points)
}

function part_two()
{
    // Run code to solve part two of the problem
}

part_one()
part_two()