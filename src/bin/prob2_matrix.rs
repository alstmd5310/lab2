use std::io;

fn get_input() -> String {
    let mut buffer = String::new();
    io::stdin().read_line(&mut buffer).expect("입력 실패");
    buffer.trim().to_string()
}

fn main() {
    println!("=== [과제 2] 행렬 덧셈 프로그램 ===");
    
    println!("행(Row) 개수:");
    let rows: usize = get_input().parse().expect("숫자만 입력");
    println!("열(Col) 개수:");
    let cols: usize = get_input().parse().expect("숫자만 입력");

    let input_matrix = |name: &str| -> Vec<Vec<i32>> {
        println!("--- {} 행렬 입력 ---", name);
        let mut mat = Vec::new();
        for i in 0..rows {
            println!("{}행 입력 (예: 1 2 3):", i + 1);
            let row: Vec<i32> = get_input().split_whitespace()
                .map(|s| s.parse().unwrap()).collect();
            mat.push(row);
        }
        mat
    };

    let a = input_matrix("A");
    let b = input_matrix("B");

    println!("--- 결과 (A + B) ---");
    for i in 0..rows {
        for j in 0..cols {
            print!("{} ", a[i][j] + b[i][j]);
        }
        println!();
    }
}
