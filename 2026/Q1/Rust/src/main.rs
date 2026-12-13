use std::{collections::HashMap, error::Error, fs};

const PATH: &str = "../input";

fn main() {
    let input_nums: Vec<i32> = parse_input(PATH).unwrap();

    let mut counts: HashMap<i32, usize> = HashMap::new();
    let mut top_three: Vec<i32> = Vec::new();
    let mut bot_three: Vec<i32> = Vec::new();

    // Get counts of each number
    for num in input_nums {
        counts.entry(num).and_modify(|val| *val += 1).or_insert(0);
    }

    // Now, iterate over counts and update the top and bottom three freq values
    for (num, _) in &counts {
        if top_three.len() < 3 {
            top_three.push(num.clone());
            bot_three.push(num.clone());
        } else {
            let (top, bot) = get_min_max_idx(&top_three, &bot_three, &counts);

            if counts[num] > counts[&top_three[top]] {
                top_three[top] = num.clone();
            }

            if counts[num] < counts[&bot_three[bot]] {
                bot_three[bot] = num.clone();
            }
        }
    }

    let part1: i64 = top_three.iter().map(|&x| x as i64).product();
    let part2: i64 = bot_three.iter().map(|&x| x as i64).product();

    println!("The answers are: {part1} and {part2}")
}

///////////////// HELPER FUNCTIONS ////////////////
fn parse_input(path: &str) -> Result<Vec<i32>, Box<dyn Error>> {
    let input = fs::read_to_string(path)?;

    let nums = input
        .lines()
        .map(|line| line.trim().parse::<i32>())
        .collect::<Result<Vec<i32>, _>>()?;

    Ok(nums)
}

fn get_min_max_idx(
    top: &Vec<i32>,
    bottom: &Vec<i32>,
    counts: &HashMap<i32, usize>,
) -> (usize, usize) {
    let mut least_top: usize = 0;
    let mut most_bot: usize = 0;

    for i in 0..3 {
        let curr_top_elem_count = counts[&top[i]];
        let curr_bot_elem_count = counts[&bottom[i]];

        if curr_top_elem_count < counts[&top[least_top]] {
            least_top = i;
        }

        if curr_bot_elem_count > counts[&bottom[most_bot]] {
            most_bot = i;
        }
    }

    (least_top, most_bot)
}
