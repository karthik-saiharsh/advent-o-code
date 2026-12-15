use std::{collections::HashSet, error::Error, fs};

const PATH: &str = "../input";

type Point = (isize, isize);
type Square = (Point, Point, Point, Point);

fn main() {
    let mut matrix: Vec<Vec<char>> = Vec::new();

    populate_matrix(&mut matrix).unwrap();

    // Part 1 solution
    let mut squares: i32 = 0;
    for i in 1..matrix.len() {
        squares += do_pass(i, &matrix);
    }

    println!("{squares}");

    // Part 2 Solution
    let hashes: Vec<Point> = fetch_hash_coords(&matrix);
    let mut seen_squares: HashSet<Square> = HashSet::new();
    squares = 0;

    // Enumera all pairs of hashes and count squares
    for p1 in hashes.iter() {
        for p2 in hashes.iter() {
            if p1 != p2 {
                let (x1, y1) = p1;
                let (x2, y2) = p2;

                let vector: Point = (x2 - x1, y2 - y1);

                let clockwise: Point = (-vector.1, vector.0);
                let anti_clockwise: Point = (vector.1, -vector.0);

                // Check clockwise rotated square
                let (x3, y3) = (x1 + clockwise.0, y1 + clockwise.1);
                let (x4, y4) = (x2 + clockwise.0, y2 + clockwise.1);

                let square: Square = ((p1.0, p1.1), (p2.0, p2.1), (x3, y3), (x4, y4));
                if check_rotated_square_uniq(&square, &matrix, &mut seen_squares) {
                    squares += 1;
                }

                // Check anti clockwise rotated square
                let (x3, y3) = (x1 + anti_clockwise.0, y1 + anti_clockwise.1);
                let (x4, y4) = (x2 + anti_clockwise.0, y2 + anti_clockwise.1);

                let square: Square = ((p1.0, p1.1), (p2.0, p2.1), (x3, y3), (x4, y4));
                if check_rotated_square_uniq(&square, &matrix, &mut seen_squares) {
                    squares += 1;
                }
            }
        }
    }

    println!("{squares}")
}

fn populate_matrix(matrix: &mut Vec<Vec<char>>) -> Result<(), Box<dyn Error>> {
    let file: String = fs::read_to_string(PATH)?;

    for line in file.lines().into_iter() {
        let mut row: Vec<char> = Vec::new();

        for c in line.trim().chars() {
            row.push(c);
        }

        matrix.push(row);
    }

    Ok(())
}

fn check_grid_square(i: usize, j: usize, kernel_size: usize, matrix: &Vec<Vec<char>>) -> bool {
    let tl: char = matrix[i][j];
    let tr: char = matrix[i][j + kernel_size];
    let bl: char = matrix[i + kernel_size][j];
    let br: char = matrix[i + kernel_size][j + kernel_size];

    tl == '#' && tr == '#' && bl == '#' && br == '#'
}

fn do_pass(kernel_size: usize, matrix: &Vec<Vec<char>>) -> i32 {
    let mut squares: i32 = 0;
    let mut i: usize = 0;

    while i + kernel_size < matrix.len() {
        let mut j: usize = 0;
        while j + kernel_size < matrix.len() {
            if check_grid_square(i, j, kernel_size, matrix) {
                squares += 1;
            }
            j += 1;
        }
        i += 1;
    }

    squares
}

fn fetch_hash_coords(matrix: &Vec<Vec<char>>) -> Vec<Point> {
    let mut hashes: Vec<Point> = Vec::new();

    for i in 0..matrix.len() {
        for j in 0..matrix.len() {
            if matrix[i][j] == '#' {
                hashes.push((i as isize, j as isize));
            }
        }
    }

    hashes
}

fn check_point_bounds(p: &Point, n: isize) -> bool {
    p.0 >= 0 && p.0 < n && p.1 >= 0 && p.1 < n
}

fn check_rotated_square_uniq(
    sq: &Square,
    matrix: &Vec<Vec<char>>,
    seen_squares: &mut HashSet<Square>,
) -> bool {
    let n: isize = matrix.len() as isize;

    // Check Bounds of square
    if !(check_point_bounds(&sq.0, n)
        && check_point_bounds(&sq.1, n)
        && check_point_bounds(&sq.2, n)
        && check_point_bounds(&sq.3, n))
    {
        return false;
    }

    let c1: char = matrix[sq.0.0 as usize][sq.0.1 as usize];
    let c2: char = matrix[sq.1.0 as usize][sq.1.1 as usize];
    let c3: char = matrix[sq.2.0 as usize][sq.2.1 as usize];
    let c4: char = matrix[sq.3.0 as usize][sq.3.1 as usize];

    // Check the edges are #
    if !(c1 == '#' && c2 == '#' && c3 == '#' && c4 == '#') {
        return false;
    }

    // Ensure square is unique
    let mut sorted_sq: Vec<Point> = vec![sq.0, sq.1, sq.2, sq.3];
    sorted_sq.sort();

    let sorted_sq: Square = (sorted_sq[0], sorted_sq[1], sorted_sq[2], sorted_sq[3]);

    if seen_squares.contains(&sorted_sq) {
        return false;
    }

    seen_squares.insert(sorted_sq);
    true
}
