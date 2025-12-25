use shared;

struct Vec3
{
    x: f64,
    y: f64,
    z: f64,
}

impl Vec3
{
    fn new(x: f64, y: f64, z: f64) -> Vec3
    {
        Vec3 { x, y, z }
    }
}

struct JunctionBox
{
    pos: Vec3,
    net_id: u64,
}

impl JunctionBox
{
    fn new(x: f64, y: f64, z: f64, id: u64) -> JunctionBox
    {
        JunctionBox { pos: Vec3::new(x, y, z), net_id: id }
    }

    fn distance2(&self, other: &Self) -> f64
    {
        let dx = self.pos.x - other.pos.x;
        let dy = self.pos.y - other.pos.y;
        let dz = self.pos.z - other.pos.z;
        dx*dx + dy*dy + dz*dz
    }
}

fn generate_connections(junction_boxes: &Vec<JunctionBox>) -> Vec<(usize, usize, f64)>
{
    // Vector which stores tuples of junction box ids and the distances between them
    let mut connections: Vec<(usize, usize, f64)> = Vec::with_capacity(junction_boxes.len() * junction_boxes.len() / 2);

    // Calculate distance between each of the boxes
    for id1 in 0..junction_boxes.len()
    {
        for id2 in (id1 + 1)..junction_boxes.len()
        {
            connections.push((id1, id2, junction_boxes[id1].distance2(&junction_boxes[id2])));
        }
    }

    connections
}

fn sort_connections(connections: &mut Vec<(usize, usize, f64)>)
{
    // Sort distances in ascending order
    connections.sort_unstable_by(|a, b| a.2.total_cmp(&b.2));
}

fn sort_n_connections(n: usize, connections: &mut Vec<(usize, usize, f64)>)
{
    // Sort distances in ascending order
    connections.select_nth_unstable_by(n, |a, b| a.2.total_cmp(&b.2));
    connections[..n].sort_unstable_by(|a, b| a.2.total_cmp(&b.2));
}

fn reduce_network(junction_boxes: &mut Vec<JunctionBox>, connections: &Vec<(usize, usize, f64)>, reduct_count: usize) -> u64
{
    // Counts the number of circuits that have been removed through reduction
    let mut reduction_count = 0;

    // Make the connections between the different circuits
    for conn_count in 0..reduct_count
    {
        let connection = connections[conn_count];

        let new_net_id = junction_boxes[connection.0].net_id;
        let old_net_id = junction_boxes[connection.1].net_id;

        if new_net_id == old_net_id { continue; }

        for jbox in &mut *junction_boxes
        {
            if jbox.net_id == old_net_id
            {
                jbox.net_id = new_net_id;
            }
        }

        reduction_count += 1;
    }

    reduction_count
}

fn part_one(input: &str) -> u64
{
    let mut boxes: Vec<JunctionBox> = Vec::new();
    let mut net_id = 0;

    for line in input.trim().lines()
    {
        let parts: Vec<&str> = line.split(',').collect();

        if parts.len() != 3
        {
            println!("Junction box position is not a Vec3");
            return 0;
        }

        net_id += 1;

        boxes.push(JunctionBox::new(
            parts[0].parse().expect("X-position should be an i32"),
            parts[1].parse().expect("Y-position should be an i32"),
            parts[2].parse().expect("Z-position should be an i32"),
            net_id
        ));

    }

    // Genereate a vector of all possible connections between junction boxes and their distances
    let mut connections = generate_connections(&boxes);

    // Sort the first nth generated connections
    // The n must be equal to or greater than the reduct_count later
    sort_n_connections(1_000, &mut connections);

    // Reduce the number of circuits by joining them based on closest first
    reduce_network(&mut boxes, &connections, 1_000);

    // Count the number of junction boxes in each network
    let mut circuit_sizes = vec![0_u64; net_id as usize];
    for jbox in &boxes
    {
        circuit_sizes[(jbox.net_id - 1) as usize] += 1;
    }

    // Get the product of the 3 largest circuit sizes
    circuit_sizes.sort_unstable_by(|a, b| b.cmp(a));
    circuit_sizes[0] * circuit_sizes[1] * circuit_sizes[2]
}

fn part_two(input: &str) -> u64
{
    let mut boxes: Vec<JunctionBox> = Vec::new();
    let mut network_count = 0;

    for line in input.trim().lines()
    {
        let parts: Vec<&str> = line.split(',').collect();

        if parts.len() != 3
        {
            println!("Junction box position is not a Vec3");
            return 0;
        }

        network_count += 1;

        boxes.push(JunctionBox::new(
            parts[0].parse().expect("X-position should be an i32"),
            parts[1].parse().expect("Y-position should be an i32"),
            parts[2].parse().expect("Z-position should be an i32"),
            network_count
        ));
    }

    // Genereate a vector of all possible connections between junction boxes and their distances
    let mut connections = generate_connections(&boxes);

    // Sort the generated connections
    sort_connections(&mut connections);

    // Reduce the number of circuits by joining them based on closest first
    network_count -= reduce_network(&mut boxes, &connections, 1_000);

    // Keep reducing circuits until only 1 circuit is left
    let mut conn_count = 1_000;
    let mut connection: (usize, usize, f64) = (0,0,0_f64);

    while network_count > 1
    {
        connection = connections[conn_count];
        conn_count += 1;

        let new_net_id = boxes[connection.0].net_id;
        let old_net_id = boxes[connection.1].net_id;

        if new_net_id == old_net_id { continue; }

        network_count -= 1;

        for jbox in &mut boxes
        {
            if jbox.net_id == old_net_id
            {
                jbox.net_id = new_net_id;
            }
        }
    }

    (boxes[connection.0].pos.x * boxes[connection.1].pos.x) as u64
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
