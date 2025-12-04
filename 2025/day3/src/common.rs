use std::{env, fs};

pub fn get_input() -> Result<String, String>
{
    // Get input file name
    let args: Vec<String> = env::args().collect();

    if args.len() < 2
    {
        return Err(format!("Usage: {} <input-file>", args[0]));
    }

    // Read in input
    return match fs::read_to_string(&args[1])
    {
        Ok(input) =>  Ok(input),
        Err(_) => Err("Error reading input file contents".to_string())
    };
}
