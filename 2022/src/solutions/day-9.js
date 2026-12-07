function input(input_data)
{
    const lines = input_data.split("\n")
    return lines.map(line => {
        const out = { direction: "", distance: 0 }

        const data = line.split(" ")
        out.direction = data[0]
        out.distance = parseInt(data[1])

        return out
    })
}

class PointsCollection
{
    unfiltered = []
    unique = new Set()

    add(point)
    {
        this.unfiltered.push(point.destruct())
        this.unique.add(point.stringify())
    }
}

class Point
{
    x = 0
    y = 0

    constructor(x = 0, y = 0)
    {
        this.x = x
        this.y = y
    }

    stringify()
    {
        return `${this.x},${this.y}`
    }

    destruct()
    {
        return { x: this.x, y: this.y }
    }
}

class StringSection
{
    current_position = new Point()
    last_position = new Point()

    move(dx, dy)
    {
        this.last_position.x = this.current_position.x
        this.last_position.y = this.current_position.y

        this.current_position.x += dx
        this.current_position.y += dy
    }

    follow(head)
    {
        const dx = head.current_position.x - this.current_position.x
        const dy = head.current_position.y - this.current_position.y

        const abs_dx = Math.abs(dx)
        const abs_dy = Math.abs(dy)

        if(abs_dx > 1 || abs_dy > 1)
        {
            this.last_position.x = this.current_position.x
            this.last_position.y = this.current_position.y
            
            // if(abs_dx * abs_dy === 0)
            // {
            //     this.current_position.x = head.last_position.x
            //     this.current_position.y = head.last_position.y
            // }
            // else
            // {
                const { x, y } = this.getNextPoint(head)

                this.current_position.x = x
                this.current_position.y = y
            // }
        }
    }

    getNextPoint(head)
    {
        const options =
        [
            {name: "U", x: 0, y: 1},
            {name: "D", x: 0, y: -1},
            {name: "L", x: -1, y: 0},
            {name: "R", x: 1, y: 0},
            { name: "UR", x: 1 , y: 1 },
            { name: "UL", x: -1 , y: 1 },
            { name: "DR", x: 1 , y: -1 },
            { name: "DL", x: -1 , y: -1 }
        ]

        const parsed_options = options.map(option => {
            const out = { x: 0, y: 0, dx: 0, dy: 0 }
            out.x = this.current_position.x + option.x
            out.y = this.current_position.y + option.y
            out.dx = head.current_position.x - out.x
            out.dy = head.current_position.y - out.y
            return out
        })

        // console.log(head.current_position)
        // console.log(this.current_position)
        // console.log(parsed_options)

        let option = parsed_options
        .filter(option => Math.abs(option.dx) * Math.abs(option.dy) === 0)
        .find(option => Math.abs(option.dx) + Math.abs(option.dy) === 1)

        if(!option){
            option = parsed_options.find(option => Math.abs(option.dx) + Math.abs(option.dy) === 2)
        }

        return option
    }
}

const delta =
{
    "U": {x: 0, y: 1},
    "D": {x: 0, y: -1},
    "L": {x: -1, y: 0},
    "R": {x: 1, y: 0},
    // "UR": {x: 1, y: 1},
    // "UL": {x: -1, y: 1},
    // "DR": {x: 1, y: -1},
    // "DL": {x: -1, y: -1}
}

export function part_one(input_data)
{
    const moves_list = input(input_data)

    const visited_points_1 = new PointsCollection()
    const head = new StringSection()
    const tail = new StringSection()

    visited_points_1.add(new Point(0, 0))
    for(const move of moves_list)
    {
        for(let i = 0; i < move.distance; i++)
        {
            const { x, y } = delta[move.direction]
            head.move(x, y)
            visited_points_1.add(tail.current_position)
            tail.follow(head)
        }
    }
    visited_points_1.add(tail.current_position)

    return visited_points_1.unique.size
}

export function part_two(input_data)
{
    const moves_list = input(input_data)

    const snake = [...Array(10)].map(() => new StringSection())
    const visited_points_2 = new PointsCollection()
    const tail_idx = snake.length - 1

    snake[0].type = "HEAD"
    snake[tail_idx].type = "TAIL"

    function step(snake, move)
    {
        snake.forEach((section, idx) =>
        {
            switch(idx)
            {
                case 0:
                    const { x, y } = delta[move.direction]
                    section.move(x, y)
                    // console.log(section.type, section.current_position)
                    break;

                case tail_idx:
                    section.follow(snake[idx - 1])
                    // console.log(section.type, section.current_position)
                    visited_points_2.add(section.current_position)
                    break;

                default:
                    section.follow(snake[idx - 1])
                    // console.log(idx, section.current_position)
                    break;
            }
        })
        // console.log("---------------------")
    }

    for(const move of moves_list)
    {
        for (let i = 0; i < move.distance; i++)
        {
            step(snake, move)
        }  
    }

    // console.log(visited_points_2.unique)
    return visited_points_2.unique.size
}
