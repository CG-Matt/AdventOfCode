use shared;
use std::collections::HashMap;

struct Head
{
    x: i16,
    y: i16,
    instances: u64
}

impl Head
{
    fn new(x: i16, y: i16, count: u64) -> Head
    {
        Head { x, y, instances: count }
    }
    
    fn offset_key(&self, x: i16, y: i16) -> u32
    {
        ((((self.y + y) as u32) << 16) | (self.x + x) as u32) as u32
    }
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

    /// Returns the current amount of data stored in the grid
    fn len(&self) -> usize
    {
        self.data.len()
    }

    /// Returns an x and y position on the grid from the given index
    fn pos_from_index(&self, index: usize) -> Option<(usize, usize)>
    {
        if index >= self.data.len() { return None; }

        Some((index % self.width, index / self.width ))
    }

    fn point_is_valid(&self, x: usize, y: usize) -> bool
    {
        x < self.width && y < self.height
    }
}

fn part_one(input: &str) -> u64
{
    let mut grid: Grid<char> = Grid::new(0, 1);
    let mut split_idxs: Vec<usize> = Vec::new();

    for ch in input.trim().chars()
    {
        match ch
        {
            '\n' => { grid.height += 1; }
            '^'  => { split_idxs.push(grid.len()); grid.data.push(ch); }
            'S'  => { grid.data.push('.'); }
            _    => { grid.data.push(ch); }
        }
    }

    grid.width = grid.data.len() / grid.height;
    
    let mut splits = 0_u64;

    for index in split_idxs
    {
        let (x, mut y) = grid.pos_from_index(index).expect("Split index should be on the grid");
        loop
        {
            // If moving puts us out of bounds this is a valid point
            if y < 2 { splits += 1; break; }

            // Move point up 2 spaces
            y -= 2;

            // Should not be reachable
            if *grid.at(x, y) == '^' { break; }
            
            // If split point to the right
            if *grid.at(x - 1, y) == '^' { splits += 1; break; }
            if *grid.at(x + 1, y) == '^' { splits += 1; break; }
        }
    }

    splits
}

fn part_two(input: &str) -> u64
{
    let mut grid: Grid<char> = Grid::new(0, 1);

    let mut start_index = 0_usize;
    
    for ch in input.trim().chars()
    {
        match ch
        {
            '\n' => { grid.height += 1; }
            'S'  => { start_index = grid.data.len(); grid.data.push(ch); }
            _    => { grid.data.push(ch); }
        }
    }

    grid.width = grid.data.len() / grid.height;
    
    let (start_x, start_y) = grid.pos_from_index(start_index).expect("Start index should be on the grid");

    let mut heads: Vec<Head> = Vec::new();
    let mut split_heads: HashMap<u32, Head> = HashMap::new();
    let mut paths = 0;

    heads.push(Head::new(start_x as i16, start_y as i16, 1));

    loop
    {
        for head in &mut heads
        {
            if !grid.point_is_valid(head.x as usize, (head.y + 2) as usize) { paths += head.instances; continue; }

            if *grid.at(head.x as usize, (head.y + 2) as usize) == '^'
            {
                if !split_heads.contains_key(&head.offset_key(-1, 2))
                {
                    split_heads.insert(head.offset_key(-1, 2), Head::new(head.x - 1, head.y + 2, head.instances));
                }
                else
                {
                    split_heads.get_mut(&head.offset_key(-1, 2)).expect("Must exist").instances += head.instances;
                }

                if !split_heads.contains_key(&head.offset_key(1, 2))
                {
                    split_heads.insert(head.offset_key(1, 2), Head::new(head.x + 1, head.y + 2, head.instances));
                }
                else
                {
                    split_heads.get_mut(&head.offset_key(1, 2)).expect("Must exist").instances += head.instances;
                }
            }
            else
            {
                if !split_heads.contains_key(&head.offset_key(0, 2))
                {
                    split_heads.insert(head.offset_key(0, 2), Head::new(head.x, head.y + 2, head.instances));
                }
                else
                {
                    split_heads.get_mut(&head.offset_key(0, 2)).expect("Must exist").instances += head.instances;
                }
            }
        }

        if split_heads.len() == 0 { break; }

        heads.clear();

        for (_, new_head) in split_heads
        {
            heads.push(new_head);
        }
        
        split_heads = HashMap::new();
    }

    paths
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
        10_000,
        || { part_one(&contents); },
        || { part_two(&contents); }
    );
}
