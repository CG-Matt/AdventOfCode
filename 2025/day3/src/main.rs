use shared;

fn part_one(input: &String) -> usize
{
    let mut sum: usize = 0;

    for mut line in input.lines()
    {
        line = line.trim();

        let mut a = '0';
        let mut b = '0';

        for i in 0..line.len()
        {
            let char = line.chars().nth(i).expect("Index must be less that line length");

            if char < b { continue; }
            if i + 1 < line.len()
            {
                if char > a { a = char; b = '0'; continue; }
            }
            b = char;
        }

        sum += (a as usize - 0x30) * 10;
        sum +=  b as usize - 0x30;
    }

    sum
}

fn part_two(input: &String) -> u64
{
    let mut sum: u64 = 0;

    for mut line in input.lines()
    {
        let mut number: [char; 12] = ['0'; 12];
        let mut number_index: usize = 0;            // Points to current working character
        line = line.trim();

        for i in 0..line.len()
        {
            let char = line.chars().nth(i).expect("Index must be less that line length");
            let mut consumed = false;

            if line.len() - i == number.len() - number_index - 1
            {
                number_index += 1;
                number[number_index] = char;
                continue;
            }

            if char > number[number_index]
            {
                number[number_index] = char;
                consumed = true;
            }

            for _ in 1..=number_index
            {
                if line.len() - i - 1 == number.len() - number_index - 1
                {
                    break;
                }

                if char > number[number_index - 1]
                {
                    number[number_index] = '0';
                    number_index -= 1;
                    number[number_index] = char;
                    consumed = true;
                }
            }

            if consumed { continue; }

            if number_index < number.len() - 1
            {
                number_index += 1;
                number[number_index] = char;
            }

        }

        let mut num: u64 = 0;

        for d in number
        {
            num *= 10;
            num += (d as u64) - 0x30;
        }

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
    println!("Part 1: {} Jolts", part_one(&contents));
    println!("Part 2: {} Jolts", part_two(&contents));

    // Perform benchmarking
    shared::benchmark::bench_full(
        10_000,
        || { part_one(&contents); },
        || { part_two(&contents); }
    );
}
