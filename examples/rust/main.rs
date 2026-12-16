fn main() {
    let args: Vec<String> = std::env::args().skip(1).collect();
    let out = std::process::Command::new("spot32").arg("request").args(&args).output().unwrap();
    print!("{}", String::from_utf8_lossy(&out.stdout));
}
