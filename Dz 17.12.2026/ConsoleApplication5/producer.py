from pathlib import Path

FOLDER = Path(__file__).resolve().parent
TASKS_FILE = FOLDER / "tasks.txt"
ANSWERS_FILE = FOLDER / "answers.txt"

TASKS = [
    "sum 125 375",
    "sum -40 15",
    "div 144 12",
    "div 10 0",
    "gcd 1071 462",
    "fib 90",
    "primes 100000",
    "primes 3000000",
]


def main():
    ANSWERS_FILE.write_text("", encoding="utf-8")
    lines = [f"{number} {task}" for number, task in enumerate(TASKS, start=1)]
    TASKS_FILE.write_text("\n".join(lines) + "\n", encoding="utf-8")

    print(f"Записано заданий: {len(lines)}")
    print(f"Файл: {TASKS_FILE}")
    for line in lines:
        print(f"  {line}")


if __name__ == "__main__":
    main()
