function run(input_data, descending)
{
    const lines = input_data.split("\n")

    class Point
    {
        name = ""
        x = 0
        y = 0
        height = 0

        constructor(x, y, height)
        {
            this.x = x
            this.y = y
            this.name = height
            this.height = this.letter_to_number(height)
        }

        hash()
        {
            return (this.y * 100) + this.x
        }

        letter_to_number(letter)
        {
            if(letter === "S"){ return 1 }
            if(letter === "E"){ return 26 }
            return "abcdefghijklmnopqrstuvwxyz".split("").indexOf(letter) + 1
        }

        get_coordinates()
        {
            return { x: this.x, y: this.y }
        }

        get_surrounding()
        {
            return [
                point_container.data.find(point => point.x === this.x && point.y === this.y - 1),
                point_container.data.find(point => point.x === this.x && point.y === this.y + 1),
                point_container.data.find(point => point.x === this.x - 1 && point.y === this.y),
                point_container.data.find(point => point.x === this.x + 1 && point.y === this.y)
            ].filter(point => point)
        }

        get_ascending_neightbours()
        {
            return this.get_surrounding().filter(point => point.height <= this.height + 1)
        }

        get_descending_neightbours()
        {
            return this.get_surrounding().filter(point => point.height >= this.height - 1)
        }
    }

    const matrix = lines.map((line, y) =>
    {
        return line.split("").map((point_name, x) =>
        {
            return new Point(x, y, point_name)
        })
    })

    const point_container =
    {
        data: [],
        add(point){ this.data.push(point) },
        get_by_name(name)
        {
            return this.data.find(point => point.name === name)
        },
        get_by_hash(hash)
        {
            return this.data.find(point => point.hash() === hash)
        }
    }

    matrix.forEach(line => line.forEach(point => point_container.add(point)))

    function path_finder(point_array, start_point, end_point)
    {
        const start = start_point.hash()
        const end = end_point.hash()
        const dist = {}
        const prev = {}
        let queue = []

        point_array.forEach(point =>
        {
            let vertex = point.hash()
            dist[vertex] = Infinity
            queue.push(vertex)
        })

        dist[start] = 0

        while(queue.length)
        {
            let minimum = null
            for (const current of queue)
            {
                if(minimum === null || dist[current] < dist[minimum])
                {
                    minimum = current
                }
            }
            if(minimum === end){ break }

            queue = queue.filter(point => point !== minimum)

            const point = point_container.get_by_hash(minimum)
            const surroundings = point.get_ascending_neightbours().map(point => point.hash())
            // console.log([point.get_coordinates(), point.height], surroundings.map(point => [point_container.get_by_hash(point).get_coordinates(), point_container.get_by_hash(point).height]))
            surroundings.forEach(neighbour =>
            {
                if(queue.includes(neighbour))
                {
                    let alt = dist[minimum] + 1
                    if(alt < dist[neighbour])
                    {
                        dist[neighbour] = alt
                        prev[neighbour] = minimum
                    }
                }
            })
        }

        return {
            dist,
            prev
        }
    }

    function all_path_finder(point_array, start_point)
    {
        const start = start_point.hash()
        const dist = {}
        const prev = {}
        let queue = []

        point_array.forEach(point =>
        {
            let vertex = point.hash()
            dist[vertex] = Infinity
            queue.push(vertex)
        })

        dist[start] = 0

        while(queue.length)
        {
            let minimum = null
            for (const current of queue)
            {
                if(minimum === null || dist[current] < dist[minimum])
                {
                    minimum = current
                }
            }
            const point = point_container.get_by_hash(minimum)

            if(point.height === 1){ return dist[minimum] }

            queue = queue.filter(point => point !== minimum)

            const surroundings = point.get_descending_neightbours().map(point => point.hash())
            surroundings.forEach(neighbour =>
            {
                if(queue.includes(neighbour))
                {
                    let alt = dist[minimum] + 1
                    if(alt < dist[neighbour])
                    {
                        dist[neighbour] = alt
                        prev[neighbour] = minimum
                    }
                }
            })
        }
    }

    const end = point_container.get_by_name("E")
    if(descending){ return all_path_finder(point_container.data, end) }

    const start = point_container.get_by_name("S")
    const { dist } = path_finder(point_container.data, start, end)
    return dist[end.hash()]
}

export function part_one(input_data)
{
    return run(input_data, false)
}

export function part_two(input_data)
{
    return run(input_data, true)
}
