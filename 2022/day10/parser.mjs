import { readFileSync } from "fs"

// const raw_data = readFileSync("input.txt.test", { encoding: "utf-8" })
const raw_data = readFileSync("input.txt", { encoding: "utf-8" })
const lines = raw_data.split("\n")

const height_counter_offset = 20
const screen_width = 40
const sprite = { pixels: [0, 1, 2] }

let x_register = 1
let cycle_counter = 0
let height_counter = 0
let readpoint_log = []

const commands = lines.map(line => {
    const out = { instruction: "", duration: 0 }
    
    if(line.includes(" "))
    {
        const components = line.split(" ")
        out.instruction = components[0]
        out.value = parseInt(components[1])
        out.duration = 2
    }
    else
    {
        out.instruction = line
        out.duration = 1
    }

    return out
})

const crt =
{
    current_position: 0,
    buffer: [],

    draw(pixels)
    {
        if(this.current_position >= screen_width){ this.current_position = 0 }

        if(pixels.includes(this.current_position)){ this.buffer.push("#") }
        else{ this.buffer.push(".") }

        this.current_position++
    },

    display()
    {
        console.log((this.buffer.join("").match(/.{1,40}/g) ?? []).join("\n"))
    }
}

function readRegister()
{
    if(cycle_counter === height_counter_offset + (screen_width * height_counter))
    {
        height_counter++
        readpoint_log.push({ cycle_counter: cycle_counter, x_register: x_register, strength: cycle_counter * x_register })
    }
}

for (const command of commands)
{
    // console.log(cycle_counter)
    // console.log(sprite.pixels)
    
    crt.draw(sprite.pixels)

    cycle_counter++
    readRegister()
    
    switch(command.instruction)
    {
        case "addx":
            crt.draw(sprite.pixels)
            cycle_counter++
            readRegister()
            x_register += command.value
            break;
    }

    sprite.pixels = [x_register - 1, x_register, x_register + 1]
}

crt.display()

// console.log(readpoint_log.map(log => log.strength).reduce((total, current) => total += current)) // PART 1

// console.log(sprite.pixels)