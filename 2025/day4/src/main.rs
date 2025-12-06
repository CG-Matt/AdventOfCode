use shared;

struct Grid
{
    data: Vec<u8>,
    width: usize,
    height: usize
}

impl Grid
{
    /// Returns the data point at the given coordinates in the grid
    fn at(&self, x: usize, y: usize) -> char
    {
        self.data[(y * self.width) + x] as char
    }

    fn set_at(&mut self, symbol: char, x: usize, y: usize)
    {
        self.data[(y * self.width) + x] = symbol as u8;
    }

    fn from_ascii(text: &str) -> Grid
    {
        let mut grid = Grid{ data: Vec::new(), width: 0, height: 1 };

        // We can assume that the text is an ascii stream
        for c in text.trim().as_bytes()
        {
            if *c == ('\n' as u8) { grid.height += 1; continue; }
            
            if grid.height == 1 { grid.width += 1; }

            grid.data.push(*c);
        }

        grid
    }

    /// Counts the number of symbols surrounding the current entry
    fn count_surrounding(&self, symbol: char, x: usize, y: usize) -> usize
    {
        let mut count: usize = 0;

        for dy in -1..=1
        {
            if y == 0 && dy == -1 { continue; }
            if y == (self.width - 1) && dy == 1 { continue; }

            for dx in -1..=1
            {
                if x == 0 && dx == -1 { continue; }
                if x == (self.height - 1) && dx == 1 { continue; }

                if dy == 0 && dx == 0 { continue; }

                if self.at(((x as i32) + dx) as usize, ((y as i32) + dy) as usize) == symbol
                {
                    count += 1;
                }
            }
        }

        count
    }
}

fn part_one(input: &Grid) -> usize
{
    let mut count: usize = 0;

    for y in 0..input.height
    {
        for x in 0..input.width
        {
            if input.at(x, y) == '@' && input.count_surrounding('@', x, y) < 4
            {
                count += 1;
            }
        }
    }

    count
}

fn part_two(input: &mut Grid) -> usize
{
    let mut count: usize = 0;
    let mut this_count: usize = 1;

    while this_count > 0
    {
        this_count = 0;

        for y in 0..input.height
        {
            for x in 0..input.width
            {
                if input.at(x, y) == '@' && input.count_surrounding('@', x, y) < 4
                {
                    this_count += 1;
                    input.set_at('.', x, y);
                }
            }
        }

        count += this_count;
    }

    count
}

fn main()
{
    // Read in input
    let contents = match shared::input::get()
    {
        Ok(value) => value,
        Err(err) => { println!("{}", err); return; }
    };

    // Parse Input
    let grid = Grid::from_ascii(&contents);
    let mut grid2 = Grid::from_ascii(&contents);

    // Calculate answers
    println!("Part 1: {}", part_one(&grid));
    println!("Part 2: {}", part_two(&mut grid2));

    // Perform benchmarking
    shared::benchmark::bench_full(
        10_000,
        || { part_one(&grid); },
        || { part_two(&mut grid2); }
    );
}
