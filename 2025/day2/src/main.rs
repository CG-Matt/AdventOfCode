use shared;
use std::collections::HashSet;

struct Range
{
    start: usize,
    end:  usize,
    digits: usize,
    factors: Vec<usize>,
}

impl Range
{
    fn new(start: usize, end: usize) -> Range
    {
        return Range { start: start, end: end, digits: 0, factors: Vec::new() }
    }
}

fn parse_range_with_count(range_str: &str) -> (usize, usize, usize, usize)
{
    let (start_str, end_str) = range_str.split_at(
        range_str
            .chars()
            .position(|c| c == '-')
            .expect("ID Pair must contain '-'")
    );

    let start: usize = start_str.parse().expect("ID must be numeric");
    let end: usize   = end_str.trim_start_matches('-').parse().expect("ID must be numeric");

    (start, start_str.len(), end, end_str.trim_start_matches('-').len())
}

fn parse_range(range_str: &str) -> (usize, usize)
{
    let (start, _, end, _) = parse_range_with_count(range_str);
    (start, end)
}

fn part_one(input: &String) -> usize
{
    let mut pairs: Vec<Range> = Vec::new();

    // Parse ranges
    for range in input.trim().split(',')
    {
        let (start, end) = parse_range(range);
        pairs.push(Range::new(start, end));
    }

    let mut sum = 0;

    for pair in pairs
    {
        for n in pair.start..=pair.end
        {
            let number = n.to_string();
            let (low, high) = number.split_at(number.len() / 2);

            if low == high
            {
                sum += n;
            }
        }
    }

    sum
}

fn part_two(input: &String) -> usize
{
    let mut pairs: Vec<Range> = Vec::new();

    // Parse ranges
    for range in input.trim().split(',')
    {
        let (start, start_len, end, end_len) = parse_range_with_count(range);

        for n_digits in start_len..=end_len
        {
            // Create a new range that works in the size
            let new_start: usize = if n_digits == start_len { start } else { 10usize.pow((n_digits - 1) as u32) };
            let new_end: usize = if n_digits == end_len { end } else { 10_usize.pow((n_digits) as u32) - 1 };

            let mut range = Range::new(new_start, new_end);

            range.digits = n_digits;

            for pf in 1..new_end.to_string().len()
            {
                if n_digits % pf == 0 && n_digits > 1
                {
                    range.factors.push(pf);
                }
            }

            pairs.push(range);
        }
    }

    let mut sum: usize = 0;
    let mut invalid: HashSet<usize> = HashSet::new();

    // For each pair
    for pair in pairs
    {
        // For each factor in this range
        for factor in pair.factors.to_owned()
        {
            let mut n = pair.start / 10_usize.pow(((pair.digits - factor)) as u32);

            loop
            {
                let mut new_num = 0;
                for _ in 0..pair.digits / factor
                {
                    new_num *= 10_usize.pow((factor) as u32);
                    new_num += n;
                }

                if new_num >= pair.start && new_num <= pair.end
                {
                    invalid.insert(new_num);
                }

                if new_num > pair.end
                {
                    break;
                }

                n += 1;
            }

        }
    }

    for num in invalid
    {
        sum += num;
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
        100,
        || { part_one(&contents); },
        || { part_two(&contents); }
    );
}
