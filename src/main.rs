use clap::Parser;
use meal_counter::{get_date, get_save, print_save, write_save};
use std::env;

#[derive(Parser)]
#[command(version, about, long_about = None)]
struct Cli {
    #[arg(long, short, help = "Tage auf <SET> setzen")]
    set: Option<u32>,
    #[arg(long, short, default_value_t = false, help = "Einen Tag hinzufügen")]
    add: bool,
    #[arg(long, short, default_value_t = false, help = "Einen Tag abziehen")]
    minus: bool,
    #[arg(
        long,
        short,
        default_value_t = false,
        help = "Aktuellen Stand ausgeben"
    )]
    info: bool,
    #[arg(long, short, default_value_t = false, help = "Stand auf 0 Setzen")]
    reset: bool,
}

fn main() {
    const PRICE: f32 = 2.50;
    let mut days: u32;
    let mut value: f32;
    let date: String;
    let today: String = get_date();

    let home = env::var("HOME").expect("HOME var missing!");
    let save_file_buffer = format!("{home}/.meal_counter");
    let save_file = save_file_buffer.as_str();

    let args = Cli::parse();

    if args.add {
        (days, _, _) = get_save(save_file);
        days += 1;
        value = days as f32 * PRICE;
        print_save(days, value, &today);
        write_save(days, value, save_file).unwrap();
    } else if args.minus {
        (days, _, date) = get_save(save_file);
        days -= 1;
        value = days as f32 * PRICE;
        print_save(days, value, &date);
        write_save(days, value, save_file).unwrap();
    } else if args.info {
        (days, value, date) = get_save(save_file);
        print_save(days, value, &date);
    } else if args.reset {
        days = 0;
        value = 0.00;
        println!("Tage zurückgesetzt");
        print_save(days, value, &today);
        write_save(days, value, save_file).unwrap();
    } else if let Some(days) = args.set {
        value = days as f32 * PRICE;
        print_save(days, value, &today);
        write_save(days, value, save_file).unwrap();
    } else {
        (days, value, date) = get_save(save_file);
        if date == today {
            println!("Tag wurde heute schon verändert!");
            print_save(days, value, &date);
            return;
        }
        days += 1;
        value = days as f32 * PRICE;
        print_save(days, value, &today);
        write_save(days, value, save_file).unwrap();
    }
}
