use std::path::Path;

pub struct Input
{
    contents: String,
}

impl Input
{
    pub fn load(path: &Path) -> Result<Self, String>
    {
        let contents = std::fs::read_to_string(path)
        .map_err(|err| format!("Could not read {}: {err}", path.display()))?;

        Ok(Self { contents: contents.replace("\r\n", "\n") })
    }

    pub fn full(&self) -> &str
    {
        &self.contents
    }

    pub fn lines(&self) -> std::str::Lines<'_>
    {
        self.contents.lines()
    }
}
