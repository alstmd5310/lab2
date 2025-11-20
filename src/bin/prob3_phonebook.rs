use std::collections::HashMap;
use std::io;

fn get_input() -> String {
    let mut buf = String::new();
    io::stdin().read_line(&mut buf).unwrap();
    buf.trim().to_string()
}

fn main() {
    let mut book = HashMap::new();
    println!("=== [과제 3] 전화번호부 ===");

    loop {
        println!("\n1.추가 2.검색 3.목록 4.종료");
        match get_input().as_str() {
            "1" => {
                println!("이름:"); let n = get_input();
                println!("번호:"); let p = get_input();
                book.insert(n, p);
                println!("등록됨");
            },
            "2" => {
                println!("검색할 이름:");
                match book.get(&get_input()) {
                    Some(v) => println!("번호: {}", v),
                    None => println!("없음"),
                }
            },
            "3" => println!("{:?}", book),
            "4" => break,
            _ => println!("다시 입력"),
        }
    }
}
