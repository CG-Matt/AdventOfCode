use shared;

struct Boundary
{
    x: i32,
    y: i32,
    end: i32,
}

impl Boundary
{
    fn new(x: i32, y: i32, end: i32) -> Boundary
    {
        return Boundary { x, y, end }
    }
}

struct Vec2
{
    x: i32,
    y: i32,
}

impl Vec2
{
    fn new(x: i32, y: i32) -> Vec2
    {
        Vec2 { x, y }
    }

    fn square_size(&self, other: &Self) -> u64
    {
        let dx: u32 = (self.x - other.x).abs() as u32 + 1;
        let dy: u32 = (self.y - other.y).abs() as u32 + 1;
        dx as u64 * dy as u64
    }
}

impl Eq for Vec2 { }
impl PartialEq for Vec2
{
    fn eq(&self, other: &Self) -> bool
    {
        self.x == other.x && self.y == other.y        
    }

    fn ne(&self, other: &Self) -> bool
    {
        self.x != other.x || self.y != other.y    
    }
}

fn calc_max_size(tiles: &Vec<Vec2>) -> u64
{
    // Value of largest possible rectangle
    let mut max_size = 0;

    // Calculate area between each of the boxes
    for id1 in 0..tiles.len()
    {
        for id2 in (id1 + 1)..tiles.len()
        {
            if tiles[id1].x == tiles[id2].x || tiles[id1].y == tiles[id2].y { continue; }
            let size = tiles[id1].square_size(&tiles[id2]);
            if size > max_size { max_size = size; }
        }
    }

    max_size
}

fn calc_bounded_max_size(tiles: &[Vec2]) -> u64
{
    let mut h_boundaries: Vec<Boundary> = Vec::new();
    let mut v_boundaries: Vec<Boundary> = Vec::new();

    // Calculate all horizontal and vertial boundaries
    for (tile1, tile2) in tiles.iter().zip(tiles.iter().cycle().skip(1))
    {
        if tile1.x == tile2.x
        {
            // Vertical boundary
            v_boundaries.push(Boundary::new(
                tile1.x.min(tile2.x),
                tile1.y.min(tile2.y),
                tile1.y.min(tile2.y) + (tile1.y - tile2.y).abs()
            ));
        }
        else
        {
            // Horizontal boundary
            h_boundaries.push(Boundary::new(
                tile1.x.min(tile2.x),
                tile1.y.min(tile2.y),
                tile1.x.min(tile2.x) + (tile1.x - tile2.x).abs()
            ));
        }
    }

    // Sort boundaries
    h_boundaries.sort_unstable_by_key(|b| b.y);
    v_boundaries.sort_unstable_by_key(|b| b.x);

    // Value of largest possible rectangle
    let mut max_size = 0;

    // Calculate area between each of the boxes
    for (i, tile1) in tiles.iter().enumerate()
    {
        'main: for tile2 in &tiles[i + 1..]
        {
            // Skip degenerate rectangles
            if tile1.x == tile2.x || tile1.y == tile2.y { continue; }
            
            // Calculate size
            let size = tile1.square_size(tile2);
            
            // Skip tile pair if size is smaller than previsouly computed one
            if size < max_size { continue; }

            // Get check points
            let min_x = tile1.x.min(tile2.x);
            let max_x = tile1.x.max(tile2.x);
            let min_y = tile1.y.min(tile2.y);
            let max_y = tile1.y.max(tile2.y);

            let mut s = v_boundaries.partition_point(|b| b.x < min_x);
            let mut e = v_boundaries.partition_point(|b| b.x <= max_x) - 1;
            
            // Perform boundary fully enclosed check
            for bound in &v_boundaries[s..e]
            {
                if bound.y > min_y && bound.end < max_y { continue 'main; }
            }

            s = h_boundaries.partition_point(|b| b.y < min_y);
            e = h_boundaries.partition_point(|b| b.y <= max_y) - 1;

            for bound in &h_boundaries[s..e]
            {
                if bound.x > min_x && bound.end < max_x { continue 'main; }
            }

            s = v_boundaries.partition_point(|b| b.x <= min_x);
            e = v_boundaries.partition_point(|b| b.x <= max_x) - 1;

            // Perform horizontal bounds checks with vertical bounds
            for bound in &v_boundaries[s..e]
            {
                if min_y >= bound.y && min_y < bound.end { continue 'main; }
                if max_y > bound.y && max_y <= bound.end { continue 'main; }
            }

            s = h_boundaries.partition_point(|b| b.y <= min_y);
            e = h_boundaries.partition_point(|b| b.y <= max_y) - 1;

            // Perform vertical bounds checks with horizontal bounds
            for bound in &h_boundaries[s..e]
            {
                if min_x >= bound.x && min_x < bound.end { continue 'main; }
                if max_x > bound.x && max_x <= bound.end { continue 'main; }
            }

            // Perform ray casting test
            // Select some point inside of the rectangle
            let chk_x = min_x + 1;
            let chk_y = min_y + 1;

            // Now perform ray cast test up and left
            let mut up_count = 0;
            let mut left_count = 0;

            e = v_boundaries.partition_point(|b| b.x <= chk_x);

            for bound in &v_boundaries[..e]
            {
                if bound.y < chk_y && bound.end >= chk_y { left_count += 1 }
            }

            e = h_boundaries.partition_point(|b| b.y <= chk_y);
            
            for bound in &h_boundaries[..e]
            {
                if bound.x < chk_x && bound.end >= chk_x { up_count += 1 }
            }

            // If the count is even we are outside of the shape
            if up_count   & 0b1 == 0 { continue; }
            if left_count & 0b1 == 0 { continue; }

            // All checks passed
            max_size = size;
        }
    }

    max_size
}

fn part_one(input: &str) -> u64
{
    let mut tiles: Vec<Vec2> = Vec::new();

    for line in input.trim().lines()
    {
        let parts: Vec<&str> = line.split(',').collect();

        if parts.len() != 2
        {
            println!("Red tile position is not a Vec2");
            return 0;
        }

        tiles.push(Vec2::new(
            parts[0].parse().expect("X-position should be an i32"),
            parts[1].parse().expect("Y-position should be an i32"),
        ));
    }

    // Calculate the largest possible square
    let sum = calc_max_size(&tiles);

    sum
}

fn part_two(input: &str) -> u64
{
    let mut tiles: Vec<Vec2> = Vec::new();

    for line in input.trim().lines()
    {
        let parts: Vec<&str> = line.split(',').collect();

        if parts.len() != 2
        {
            println!("Red tile position is not a Vec2");
            return 0;
        }

        tiles.push(Vec2::new(
            parts[0].parse().expect("X-position should be an i32"),
            parts[1].parse().expect("Y-position should be an i32"),
        ));
    }

    // visualise_map(&tiles);

    // Calculate the largest possible square
    let sum = calc_bounded_max_size(&tiles);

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

    // profile_part_one(&contents);
    // profile_part_two(&contents);

    // Calculate answers
    println!("Part 1: {}", part_one(&contents));
    println!("Part 2: {}", part_two(&contents));

    // Perform benchmarking
    shared::benchmark::bench_full(
        100,
        || { part_one(&contents); },
        || { part_two(&contents); }
    );
}