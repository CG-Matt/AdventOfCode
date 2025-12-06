use shared;
enum Operation
{
    Add,
    Multiply,
    Nothing
}

struct Grid<T>
{
    data: Vec<T>,
    width: usize,
    height: usize
}

impl<T> Grid<T>
{
    /// Creates a new empty grid
    fn new(width: usize, height: usize) -> Grid<T>
    {
        Grid { data: Vec::new(), width, height }
    }

    /// Returns the data point at the given coordinates in the grid
    fn at(&self, x: usize, y: usize) -> &T
    {
        &self.data[(y * self.width) + x]
    }
}

fn part_one(input: &str) -> u64
{
    // Split data into number grid and operator vector
    let (grid_data, operator_data) = input.trim().split_at(
        input.trim().rfind('\n').expect("Input must have at least 2 lines")
    );

    // Declare storage variables
    let mut num_grid: Grid<u16> = Grid::new(0, grid_data.trim().lines().count());
    let mut op_vec: Vec<Operation> = Vec::new();
    let mut sum: u64 = 0;

    // Parse number grid string into Grid struct
    for line in grid_data.trim().lines()
    {
        for token in line.split(' ')
        {
            if token.len() == 0 { continue; }
            num_grid.data.push(token.parse().expect("Values in number grid must be numeric"));
        }
    }

    // Compute grid width
    num_grid.width = num_grid.data.len() / num_grid.height;

    // Parse operator vector string into Vec struct
    for token in operator_data.trim().chars()
    {
        match token
        {
            '+' => op_vec.push(Operation::Add),
            '*' => op_vec.push(Operation::Multiply),
            _   => continue
        }
    }

    for column in 0..num_grid.width
    {
        match op_vec[column]
        {
            Operation::Add => {
                for index in 0..num_grid.height
                {
                    sum += *num_grid.at(column, index) as u64;
                }
            },
            Operation::Multiply => {
                let mut temp_sum = 1;
                for index in 0..num_grid.height
                {
                    temp_sum *= *num_grid.at(column, index) as u64;
                }
                sum += temp_sum;
            },
            Operation::Nothing => {}
        }
    }

    sum
}

fn part_two(input: &str) -> u64
{
    // Declare storage variables
    let mut data_grid = Grid::new(0, input.trim().lines().count());

    // Parse input string into Grid struct
    for line in input.trim_matches('\n').lines()
    {
        for token in line.chars()
        {
            data_grid.data.push(token);
        }
    }

    // Compute grid width
    data_grid.width = data_grid.data.len() / data_grid.height;

    let mut sum = 0;
    let mut numbers: Vec<u64> = Vec::new();

    for column in 0..data_grid.width
    {
        let mut number = 0;
        let mut operation = Operation::Nothing;

        for index in 0..data_grid.height
        {
            match *data_grid.at(data_grid.width - column - 1, index)
            {
                ' ' => { continue; },
                '+' => { operation = Operation::Add },
                '*' => { operation = Operation::Multiply },
                ch =>
                {
                    number *= 10;
                    number += (ch as u64) - 0x30;
                }
            }
        }

        if number == 0 { continue; }

        numbers.push(number);

        match operation
        {
            Operation::Add =>
            {
                for number in &numbers
                {
                    sum += number;
                }
                numbers.clear();
            },
            Operation::Multiply =>
            {
                let mut temp_sum = 1;
                for number in &numbers
                {
                    temp_sum *= number;
                }
                sum += temp_sum;
                numbers.clear();
            },
            Operation::Nothing => { }
        }
    }

    sum
}

fn main()
{
    // Read in input
    let contents = match shared::input::get()
    {
        Ok(value) => value,
        Err(err) => { println!("{}", err); return; }
    };

    // Calculate answers
    println!("Part 1: {}", part_one(&contents));
    println!("Part 2: {}", part_two(&contents));

    // Perform benchmarking
    shared::benchmark::bench_full(
        100_000,
        || { part_one(&contents); },
        || { part_two(&contents); }
    );
}
