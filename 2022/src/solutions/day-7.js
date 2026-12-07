class Directory
{
    name = ""
    parent = {}
    size = 0
    children = []
    
    constructor(name, parent)
    {
        this.name = name
        this.parent = parent
    }

    cd(dir){ return this.children.find(child => child.name === dir) }
}

function input(input_data)
{
    const lines = input_data.split("\n")

    const parsed_lines = lines.map(line =>
    {
        if(line.startsWith("$"))
        {
            const OUT = { type: "command", command: "" }

            const components = line.slice(2).split(" ")
            OUT.command = components.shift()
            if(OUT.command === "cd"){ OUT.dir = components.shift() }

            return OUT
        }
        else if(!isNaN(parseInt(line.split(" "))))
        {
            const OUT = { type: "file", name: "", size: 0 }

            const components = line.split(" ")
            OUT.size = parseInt(components.shift())
            OUT.name = components.shift()

            return OUT
        }
    }).filter(line => line !== undefined)

    let total_size = 0
    const all_directories = []
    const tree = new Directory("/")
    let current_dir;

    parsed_lines.forEach(line =>
    {
        if(line.type === "command")
        {
            if(line.command !== "cd"){ return }

            switch(line.dir)
            {
                case "/":
                    current_dir = tree
                    break;

                case "..":
                    current_dir = current_dir.parent
                    break;

                default:
                    current_dir.children.push(new Directory(line.dir, current_dir))
                    current_dir = current_dir.cd(line.dir)
                    break;
            }
        }
        else
        {
            total_size += line.size
            current_dir.size += line.size
        }
    })

    function displayTree(directory, depth = 0)
    {
        console.log(`${" ".repeat(depth * 2)}- ${directory.name} (object with size: ${directory.size})`)
        if(directory?.children.length > 0)
        {
            directory.children.forEach(child =>
            {
                displayTree(child, depth + 1)
            })
        }
    }

    function sumDirectories(directory)
    {
        let sum = 0

        if(directory?.children.length > 0) {
            sum += directory.children.map(child => sumDirectories(child)).reduce((total, current) => total += current, 0)
        }
        sum += directory.size

        directory.size = sum
        return sum
    }

    tree.size = sumDirectories(tree)

    function destructureTree(directory)
    {
        directory.children?.forEach(child =>
        {
            all_directories.push(child)
        })
        delete directory.children
    }

    destructureTree(tree)
    while(all_directories.find(directory => directory.children))
    {
        destructureTree(all_directories.find(directory => directory.children))
    }
    all_directories.push(tree)

    const data_out = all_directories.map(directory =>
    {
        directory.parent_name = directory.parent?.name
        delete directory.parent

        return directory
    })

    if(tree.size !== total_size){ console.log("WARNING: TREE SIZE AND TOTAL SIZE ARE DIFFERENT") }

    return data_out
}

export function part_one(input_data)
{
    const data_out = input(input_data)
    return data_out.filter(dir => dir.size <= 100_000).map(dir => dir.size).reduce((total, current) => total += current, 0)
}

export function part_two(input_data)
{
    const data_out = input(input_data)
    const used_space = data_out.find(dir => dir.name === "/")?.size
    const disk_space = 70_000_000
    const free_space = disk_space - used_space
    const update_size = 30_000_000
    const extra_space_required = update_size - free_space

    return data_out.filter(dir => dir.size >= extra_space_required).sort((a, b) => a.size - b.size)[0].size
}
