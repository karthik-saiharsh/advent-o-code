use std::{collections::{HashSet, VecDeque}, fs};

const PATH: &str = "../input";

fn main() {
    let instructions = get_instructions();

    // Part 1
    let possible_instructions = generate_possible_instructions(&instructions);
    let mut results: HashSet<i32> = HashSet::new();

    for instruction in possible_instructions {
        results.insert(process_instruction(instruction));
    }

    let part1: i32 = results.iter().sum();
    
    // Part 2
    // BFS until results exeeds 9999
    let mut visited: HashSet<i32> = HashSet::new();
    let mut queue: VecDeque<i32> = VecDeque::from(vec![0]);

    while !queue.is_empty() {
        let curr: i32 = queue.pop_front().unwrap();

        if !visited.contains(&curr) && curr <= 9999 {
            visited.insert(curr);
            let i1: String = format!("[{curr}]");
            
            // Expand neighbours
            for inst in &instructions {
                let result = process_instruction(vec![i1.clone(), inst.to_owned()]);
                queue.push_back(result);
            }
        }
    }

    let part2: i32 = visited.iter().sum();

    println!("{part1}\n{part2}");
    
}

fn get_instructions() -> Vec<String> {
    let line: String = fs::read_to_string(PATH).unwrap();
    let instructions: Vec<String> = line
        .trim()
        .split_whitespace()
        .map(|x| x.to_string())
        .collect();

    instructions
}

fn process_instruction(instruction_set: Vec<String>) -> i32 {
    let mut result: i32 = 0;

    for instruction in &instruction_set {
        let de_bracketed: &str = &instruction[1..instruction.len() - 1];

        if de_bracketed[0..].starts_with('*') {
            let num = de_bracketed[1..].parse::<i32>().unwrap();
            result *= num;
        } else if de_bracketed[0..].starts_with('/') {
            let num = de_bracketed[1..].parse::<i32>().unwrap();
            result /= num;
        } else if de_bracketed.contains("->") {
            let parts: Vec<String> = de_bracketed.split("->").map(|x| x.to_string()).collect();
            let curr: String = result.to_string();
            let mut new_result: String = String::new();

            for c in curr.chars() {
                if parts.first().and_then(|x| x.chars().next()) == Some(c) {
                    new_result.push(parts.last().and_then(|x| x.chars().next()).unwrap());
                } else {
                    new_result.push(c);
                }
            }

            result = new_result.parse::<i32>().unwrap();
        } else if de_bracketed[0..].starts_with('o') {
            result = format!("{:o}", result).parse::<i32>().unwrap();
        } else if de_bracketed[0..].starts_with('b') {
            result /= 10;
        } else {
            let num = de_bracketed.parse::<i32>().unwrap();
            result = (result * 10) + num;
        }
    }

    result
}

fn generate_possible_instructions(instructions: &Vec<String>) -> Vec<Vec<String>> {
    let mut possible_instructions: Vec<Vec<String>> = Vec::new();

    for first in instructions {
        let f = vec![first.to_owned()];
        possible_instructions.push(f);

        for second in instructions {
            let s = vec![first.to_owned(), second.to_owned()];
            possible_instructions.push(s);

            for third in instructions {
                let t = vec![first.to_owned(), second.to_owned(), third.to_owned()];
                possible_instructions.push(t);
            }
        }
    }

    possible_instructions
}
