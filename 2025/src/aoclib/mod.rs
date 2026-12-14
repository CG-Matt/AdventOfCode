use std::path::PathBuf;

pub mod benchmark;
pub mod input;

pub fn setup(day: u32) -> Result<Option<input::Input>, String>
{
    // Process command line arguments
    let mut args = std::env::args();
    let program = args.next().unwrap();
    let mut input_path_override = None;
    let mut use_sample = false;

    while let Some(argument) = args.next()
    {
        match argument.as_str()
        {
            "-i" | "--input" =>
            {
                let path = args
                    .next()
                    .ok_or_else(|| format!("Too few arguments, expected <file-path> after {argument}"))?;
                input_path_override = Some(PathBuf::from(path));
            }
            "-t" => use_sample = true,
            "--help" =>
            {
                print_usage(&program);
                return Ok(None);
            }
            _ =>
            {
                return Err(format!("Unknown argument: {argument}. Use --help for usage."));
            }
        }
    }

    let path = input_path_override.unwrap_or_else(|| {
        let suffix = if use_sample { ".sample.txt" } else { ".txt" };
        PathBuf::from(format!("input/day-{day}{suffix}"))
    });

    input::Input::load(&path).map(Some)
}

pub fn print_usage(program_name: &str)
{
    println!("Usage: {program_name} [-t] [-i <path>]");
    println!("  -t                  Use the sample input");
    println!("  -i, --input <path>  Use a specific input file");
}
