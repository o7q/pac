use std::{env, process::Command};

static VERSION: &str = "v1.0.3";

fn print_invalid_options() {
    println!("Invalid options were provided, please use the following syntax:");
    println!("   pac [command] <argument(s)>");
    println!("Or type \"pac help\" for help");
}

fn print_no_packages_specified() {
    println!("No packages were specified!");
}

fn print_help() {
    println!("pac {}", VERSION);
    println!("   h,  help          | show this help screen");
    println!("   l,  list          | list all packages");
    println!("   la, list-aur      | list all AUR packages");
    println!("   lu, list-user     | list all user installed packages");
    println!("   i,  install       | install packages");
    println!("   u,  update        | update all packages");
    println!("   r,  remove        | remove packages");
    println!("   ru, remove-unused | remove unused (orphaned) packages");
}

fn run(name: &str, args: &[&str]) {
    let _ = Command::new(name).args(args).status();
}

fn run_capture_output(name: &str, args: &[&str]) -> String {
    match Command::new(name).args(args).output() {
        Ok(output) => String::from_utf8_lossy(&output.stdout).to_string(),
        Err(_) => String::new(),
    }
}

fn operation_list() {
    run("yay", &["-Q"]);
}

fn operation_list_aur() {
    run("yay", &["-Qm"]);
}

fn operation_list_user() {
    run("yay", &["-Qe"]);
}

fn operation_install(packages: &[String]) {
    if packages.len() == 0 {
        print_no_packages_specified();
        return;
    }

    let mut args = vec!["-S"];
    for package in packages {
        args.push(package);
    }
    run("yay", &args);
}

fn operation_update() {
    run("yay", &[]);
}

fn operation_remove(packages: &[String]) {
    if packages.len() == 0 {
        print_no_packages_specified();
        return;
    }

    let mut args = vec!["-Rs"];
    for package in packages {
        args.push(package);
    }
    run("yay", &args);
}

fn operation_remove_unused() {
    let output = run_capture_output("yay", &["-Qdtq"]);
    let names: Vec<String> = output.lines().map(str::to_owned).collect();

    if names.len() == 0 {
        println!("No unused packages were found!");
        return;
    }

    operation_remove(&names);
}

fn main() {
    let args: Vec<String> = env::args().skip(1).collect();

    if args.len() == 0 {
        print_invalid_options();
        return;
    }

    match args[0].as_str() {
        "h" | "help" => print_help(),
        "l" | "list" => operation_list(),
        "la" | "list-aur" => operation_list_aur(),
        "lu" | "list-user" => operation_list_user(),
        "i" | "install" => operation_install(&args[1..]),
        "u" | "update" => operation_update(),
        "r" | "remove" => operation_remove(&args[1..]),
        "ru" | "remove-unused" => operation_remove_unused(),
        _ => print_invalid_options(),
    }
}
