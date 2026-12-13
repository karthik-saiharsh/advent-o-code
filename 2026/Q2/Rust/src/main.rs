use std::collections::HashMap;
use std::error::Error;
use std::fs;

const INPUT: &str = "../input";
const WAYPOINTS: &str = "roygbv";
const WAYPOINTS_DESC: &str = "rvbgyo";
const WAYPOINTS_LEN: usize = 6;

fn main() {
    let program: String = get_program(INPUT).unwrap();
    let p1 = part1(&program);
    let p2 = part2(&program);

    println!("{p1}");
    println!("{p2}");
}

fn part1(program: &str) -> i16 {
    let mut dist: i16 = 0;
    let mut k: usize = 0;

    for c in program.chars() {
        dist += 1;
        k = (k + 1) % WAYPOINTS_LEN;

        while WAYPOINTS.as_bytes()[k] as char != c {
            k = (k + 1) % WAYPOINTS_LEN;
            dist += 1;
        }
    }

    dist
}

fn part2(program: &str) -> i16 {
    let mut counts: HashMap<char, i16> = HashMap::new();

    for c in program.chars() {
        counts.entry(c).and_modify(|x| *x += 1).or_insert(1);
    }

    let mut dist: i16 = 0;
    let mut curr = 'r';

    for c in WAYPOINTS_DESC.chars() {
        if counts.contains_key(&c) {
            dist += calc_dist(curr, c);
            dist += (counts[&c] - 1) * 6;
            curr = c;
        }
    }

    dist
}

//////////// HELPER FUNCTIONS ////////////
fn get_program(path: &str) -> Result<String, Box<dyn Error>> {
    let input = fs::read_to_string(path)?;

    Ok(input.trim().to_string())
}

fn calc_dist(from: char, to: char) -> i16 {
    let mut idx = WAYPOINTS.find(from).unwrap();
    let mut dist: i16 = 0;

    idx = (idx + 1) % WAYPOINTS_LEN;
    dist += 1;

    while WAYPOINTS.as_bytes()[idx] as char != to {
        idx = (idx + 1) % WAYPOINTS_LEN;
        dist += 1
    }

    dist
}
