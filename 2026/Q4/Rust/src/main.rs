use std::{collections::HashMap, error::Error, fs};

const PATH: &str = "../input";

fn main() {
    let codes: Vec<String> = get_codes(PATH).unwrap();

    // Part 1
    let mut sum: i32 = 0;

    for code in &codes {
        sum += get_len(code);
    }

    // Part 2
    let full_code = codes.join("");

    println!("{sum}, {}", get_len(&full_code));
}

fn get_codes(input: &str) -> Result<Vec<String>, Box<dyn Error>> {
    let file_data: String = fs::read_to_string(input)?;
    let bcodes: Vec<String> = file_data.lines().map(str::to_owned).collect();
    Ok(bcodes)
}

fn get_len(bcode: &str) -> i32 {
    for len in 1..=bcode.len() {
        let mut pattern: HashMap<usize, char> = HashMap::new();
        let mut valid: bool = true;

        for (i, col) in bcode.chars().enumerate() {

            if col == '?' {
                continue;
            }

            let idx_pattern: usize = i % len;

            if pattern.contains_key(&idx_pattern) && pattern[&idx_pattern] != col {
                valid = false;
                break;
            } else {
                pattern.insert(idx_pattern, col);
            }
        }

        if valid {
            return len as i32;
        }
    }

    0
}
