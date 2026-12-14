use std::time::{Duration, Instant};

pub struct BenchResult
{
    pub total: Duration,
    pub avg: Duration,
}

pub fn bench<F>(mut f: F, iterations: usize) -> BenchResult
where
    F: FnMut(),
{
    let mut samples = Vec::with_capacity(iterations);

    for _ in 0..iterations
    {
        let start = Instant::now();
        f();
        samples.push(start.elapsed());
    }

    // Compute average
    let total: Duration = samples.iter().copied().sum();
    let avg = total / iterations as u32;

    BenchResult { total, avg }
}

pub fn bench_full<F1, F2>(iterations: usize, part1: F1, part2: F2) -> ()
where
    F1: FnMut(),
    F2: FnMut(),
{
    let part_one_bench = bench(part1, iterations);
    let part_two_bench = bench(part2, iterations);

    println!("Running for {} iterations...", iterations);
    println!("Part 1: Total: {}ms, average/iter: {:.3}μs", part_one_bench.total.as_millis(), part_one_bench.avg.as_nanos() as f32 / 1_000_f32);
    println!("Part 2: Total: {}ms, average/iter: {:.3}μs", part_two_bench.total.as_millis(), part_two_bench.avg.as_nanos() as f32 / 1_000_f32);
}