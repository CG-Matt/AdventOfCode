use shared;
use std::collections::HashSet;

struct IDPair
{
    first: usize,
    last:  usize,
    digits: usize,
    factors: Vec<usize>,
}

fn part_one(input: &String) -> usize
{
    let mut pairs: Vec<IDPair> = Vec::new();

    // Parse ranges
    for range in input.trim().split(',')
    {
        let (start_str, end_str) = range.split_at(
            range
                .chars()
                .position(|c| c == '-')
                .expect("ID Pair must contain '-'")
            );
        
        let start = start_str.parse().expect("Must start with some ID");
        let end = end_str.trim_start_matches('-').parse().expect("Must end with some ID");
        
        pairs.push(IDPair { first: start, last: end, digits: 0, factors: Vec::new() });
    }

    let mut sum = 0;

    for pair in pairs
    {
        for n in pair.first..=pair.last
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
    let mut pairs: Vec<IDPair> = Vec::new();

    // Parse ranges
    for range in input.trim().split(',')
    {
        let (start_str, mut end_str) = range.split_at(
            range
                .chars()
                .position(|c| c == '-')
                .expect("ID Pair must contain '-'")
            );
        
        // Remove '-' from start of end_str
        end_str = end_str.trim_start_matches('-');

        // Get starting and ending numbers
        let start = start_str.parse().expect("Must start with some ID");
        let end = end_str.parse().expect("Must end with some ID");
        
        for n_digits in start_str.len()..=end_str.len()
        {
            // Create a new range that works in the size
            let new_start: usize = if n_digits == start_str.len() { start } else { 10usize.pow((n_digits - 1) as u32) };
            let new_end: usize = if n_digits == end_str.len() { end } else { 10_usize.pow((n_digits) as u32) - 1 };

            // Set up factor set
            let mut loc_factors: Vec<usize> = Vec::new();

            for pf in 1..new_end.to_string().len()
            {
                if n_digits % pf == 0 && n_digits > 1
                {
                    loc_factors.push(pf);
                }
            }

            pairs.push(IDPair { first: new_start, last: new_end, digits: n_digits, factors: loc_factors });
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
            let mut n = pair.first / 10_usize.pow(((pair.digits - factor)) as u32);

            loop
            {
                let mut new_num = 0;
                for _ in 0..pair.digits / factor
                {
                    new_num *= 10_usize.pow((factor) as u32);
                    new_num += n;
                }

                if new_num >= pair.first && new_num <= pair.last
                {
                    invalid.insert(new_num);
                }

                if new_num > pair.last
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
