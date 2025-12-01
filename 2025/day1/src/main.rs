use std::{env, fs};

enum Direction
{
    LEFT,
    RIGHT,
}

struct Movement
{
    direction: Direction,
    amount: u16,
}

fn part_one(input: &String)
{
    let mut dial: u16 = 50;
    let mut pass: u16 = 0;
    let mut combo: Vec<u16> = Vec::new();

    for line in input.lines()
    {
        // Ensure the line has some characters
        if line.trim().len() == 0 { continue };

        // Split into direction and count
        let (dir_str, number) = line.split_at(1);
        
        if number.len() == 0
        {
            panic!("Movement amount not present.");
        }

        // Parse count
        let mut count: u16 = number.parse().unwrap();

        count %= 100;

        // Parse direction
        count = match dir_str.chars().nth(0).unwrap()
        {
            'L' => 100 - count,
            'R' => count,
             c  => {
                panic!("Unknown direction: {}", c);
            }
        };

        // Add to movement list
        combo.push(count);
    }

    for movement in combo
    {
        dial = (dial + movement) % 100;
        pass += (dial == 0) as u16;
    }

    println!("The password is: {}", pass);
}

fn part_two(input: &String)
{
    let mut dial: u16 = 50;
    let mut pass: u16 = 0;
    let mut combo: Vec<Movement> = Vec::new();

    for line in input.lines()
    {
        // Ensure the line has some characters
        if line.trim().len() == 0 { continue };

        // Split into direction and count
        let (dir_str, number) = line.split_at(1);
        
        if number.len() == 0
        {
            panic!("Movement amount not present.");
        }

        // Movement struct
        let mut mov = Movement { direction: Direction::LEFT, amount: 0};

        // Parse count
        mov.amount = number.parse().unwrap();

        // Parse direction
        mov.direction = match dir_str.chars().nth(0).unwrap()
        {
            'L' => Direction::LEFT,
            'R' => Direction::RIGHT,
             c  => {
                panic!("Unknown direction: {}", c);
            }
        };

        // Add to movement list
        combo.push(mov);
    }

    for mut movement in combo
    {
        pass += movement.amount / 100;
        movement.amount %= 100;

        match movement.direction {
            Direction::LEFT => {
                pass += (movement.amount == dial) as u16;
                
                if movement.amount > dial
                {
                    pass += (dial != 0) as u16; 
                    dial += 100;
                }
                
                dial -= movement.amount;
            }
            Direction::RIGHT => {
                dial += movement.amount;

                if dial >= 100
                {
                    dial -= 100;
                    pass += 1;
                }
            }
        }

    }

    println!("The password is: {}", pass);
}

fn main()
{
    let args: Vec<String> = env::args().collect();

    if args.len() < 2
    {
        println!("Usage: {}: <input-file>", args[0]);
        return;
    }

    // Read in input
    let contents = fs::read_to_string(&args[1]).expect("Error reading input file contents");

    part_one(&contents);
    part_two(&contents);
}
