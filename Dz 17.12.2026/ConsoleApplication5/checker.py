import sys
import time
from pathlib import Path

from solver import solve

FOLDER = Path(__file__).resolve().parent
TASKS_FILE = FOLDER / "tasks.txt"
ANSWERS_FILE = FOLDER / "answers.txt"


def read_lines(path):
    if not path.exists():
        return []
    lines = path.read_text(encoding="utf-8").splitlines()
    return [line.strip() for line in lines if line.strip()]


def read_tasks():
    tasks = {}
    for line in read_lines(TASKS_FILE):
        number, _, task = line.partition(" ")
        tasks[number] = task
    return tasks


def read_answers():
    answers = {}
    for line in read_lines(ANSWERS_FILE):
        parts = line.split()
        if len(parts) != 4:
            print(f"Повреждённая строка ответа: {line}")
            continue
        number, status, value, elapsed = parts
        answers[number] = (status, value, float(elapsed))
    return answers


def main():
    tasks = read_tasks()
    if not tasks:
        print("Заданий нет: сначала запустите producer.py")
        return 1

    answers = read_answers()
    missing = []
    different = []
    cpp_total = 0.0
    python_total = 0.0

    header = f"{'№':>3}  {'Задание':<18}{'Ответ C++':<26}{'Ответ Python':<26}{'C++, мс':>10}{'Python, мс':>12}  Итог"
    print(header)
    print("-" * len(header))

    for number, task in tasks.items():
        if number not in answers:
            missing.append(number)
            print(f"{number:>3}  {task:<18}{'нет ответа':<26}")
            continue

        status, value, cpp_time = answers[number]
        start = time.perf_counter()
        expected = solve(task)
        python_time = (time.perf_counter() - start) * 1000

        cpp_total += cpp_time
        python_total += python_time
        matched = (status, value) == expected
        if not matched:
            different.append(number)

        cpp_text = f"{status} {value}"
        python_text = " ".join(expected)
        verdict = "совпало" if matched else "РАЗЛИЧИЕ"
        print(
            f"{number:>3}  {task:<18}{cpp_text:<26}{python_text:<26}"
            f"{cpp_time:>10.4f}{python_time:>12.4f}  {verdict}"
        )

    extra = [number for number in answers if number not in tasks]

    print()
    print(f"Заданий: {len(tasks)}, с ответом: {len(tasks) - len(missing)}")
    print(f"Без ответа: {', '.join(missing) or 'нет'}")
    print(f"Лишние ответы: {', '.join(extra) or 'нет'}")
    print(f"Расхождения с Python: {', '.join(different) or 'нет'}")
    print(f"Время вычислений: C++ {cpp_total:.2f} мс, Python {python_total:.2f} мс")
    if cpp_total > 0:
        print(f"Отношение Python / C++: {python_total / cpp_total:.1f}")

    if missing or extra or different:
        print("Проверка не пройдена")
        return 1
    print("Проверка пройдена")
    return 0


if __name__ == "__main__":
    sys.exit(main())
