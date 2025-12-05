mod common;

struct Range
{
    start: usize,
    end: usize,
}

impl Range
{
    fn new(start: usize, end: usize) -> Range
    {
        Range { start: start, end: end }
    }

    fn from_text(text: &str) -> Range
    {
        let mut range = Range{ start: 0, end: 0 };

        let parts: Vec<&str> = text.trim().split('-').collect();

        if parts.len() != 2
        {
            panic!("Range must be of the format <usize>-<usize>");
        }

        range.start = parts[0].trim().parse().expect("Range start must be a number");
        range.end   = parts[1].trim().parse().expect("Range end must be a number");
        range
    }
}

fn id_in_range(ranges: &Vec<Range>, id: usize) -> bool
{
    match ranges.into_iter().find(|range| { range.start <= id && range.end >= id })
    {
        Some(_) => true,
        None => false
    }
}

fn find_overlapping(ranges: &Vec<Range>, new_range: &Range) -> Option<usize>
{
    ranges.into_iter().position(|range| {
        (new_range.start >= range.start && new_range.start <= range.end) ||
        (new_range.end   >= range.start && new_range.end   <= range.end) ||
        (range.start >= new_range.start && range.end <= new_range.end)
    })
}

fn flatten_ranges(ranges: Vec<Range>) -> Vec<Range>
{
    let mut new_ranges: Vec<Range>;
    let mut to_flatten = ranges;
    let mut flattened = false;

    while !flattened
    {
        new_ranges = Vec::new();
        flattened = true;
        
        for new_range in to_flatten
        {
            match find_overlapping(&new_ranges, &new_range)
            {
                Some(range_index) =>
                {
                    flattened = false;

                    // print!("Flattening: {:15}-{:15} + {:15}-{:15} -> ",
                    //     new_ranges[range_index].start,
                    //     new_ranges[range_index].end,
                    //     new_range.start,
                    //     new_range.end
                    // );

                    new_ranges[range_index].start = new_ranges[range_index].start.min(new_range.start);
                    new_ranges[range_index].end = new_ranges[range_index].end.max(new_range.end);

                    // println!("{:15}-{:15}", new_ranges[range_index].start, new_ranges[range_index].end);
                },
                None =>
                {
                    new_ranges.push(Range::new(new_range.start, new_range.end));
                }
            }
        }

        to_flatten = new_ranges;
    }

    to_flatten
}

fn part_one(ranges: &Vec<Range>, available_ids: &str)
{
    let mut count: usize = 0;

    for id_str in available_ids.lines()
    {
        let id: usize = id_str.trim().parse().expect("Ingredient ID should be parseable");

        if id_in_range(&ranges, id)
        {
            count += 1;
        }
    }

    println!("Part 1: {}", count);
}

fn part_two(ranges: &Vec<Range>)
{
    let mut count: usize = 0;

    for range in ranges
    {
        count += (range.end - range.start) + 1;
    }

    println!("Part 2: {}", count);
}

fn main()
{
    // Read in input
    let contents = match common::get_input()
    {
        Ok(value) => value,
        Err(err) => { println!("{}", err); return; }
    };

    let parts: Vec<&str> = contents.split("\n\n").collect();

    if parts.len() != 2
    {
        println!("Unable to retrieve fresh_id_ranges and available_ids.");
        return;
    }

    let fresh_id_ranges = parts[0].trim();
    let available_ids = parts[1].trim();

    let mut ranges: Vec<Range> = Vec::new();

    for range in fresh_id_ranges.lines()
    {
        ranges.push(Range::from_text(range));
    }

    // println!("Starting with {} ranges", ranges.len());

    // println!("Original ranges:");
    // for range in &ranges
    // {
    //     println!("  * {} -> {}", range.start, range.end);
    // }

    let new_ranges = flatten_ranges(ranges);

    // println!("Final range count: {}", new_ranges.len());

    // ranges_non_overlapping(new_ranges);

    // println!("Flattened Ranges:");
    // for range in &new_ranges
    // {
    //     println!("  * {} -> {}", range.start, range.end);
    // }

    // Run solutions
    part_one(&new_ranges, available_ids);
    part_two(&new_ranges);
}
