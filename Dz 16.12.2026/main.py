import random
import subprocess
import sys
import time
from pathlib import Path

COUNT = 1_000_000
ROOT = Path(__file__).resolve().parent
EXE_NAME = "ConsoleApplication4.exe"
EXE_DIRS = ["x64/Release", "Release", "x64/Debug", "Debug"]


def find_exe():
    for folder in EXE_DIRS:
        path = ROOT / folder / EXE_NAME
        if path.exists():
            return path
    sys.exit("Программа на C++ не найдена. Сначала соберите проект в Release x64.")


def sort_with_cpp(exe, numbers):
    data = "\n".join(map(str, numbers))
    process = subprocess.run([str(exe)], input=data, capture_output=True, text=True)
    if process.returncode != 0:
        sys.exit(f"Ошибка программы на C++: {process.stderr.strip()}")
    result = [int(item) for item in process.stdout.split()]
    return result, float(process.stderr)


def sort_with_python(numbers):
    start = time.perf_counter()
    result = sorted(numbers)
    return result, time.perf_counter() - start


def main():
    exe = find_exe()
    numbers = [random.randint(-1_000_000_000, 1_000_000_000) for _ in range(COUNT)]

    start = time.perf_counter()
    cpp_result, cpp_time = sort_with_cpp(exe, numbers)
    total_time = time.perf_counter() - start
    python_result, python_time = sort_with_python(numbers)

    print(f"Программа C++: {exe.relative_to(ROOT)}")
    print(f"Количество чисел: {COUNT}")
    print(f"Время сортировки C++: {cpp_time:.4f} с")
    print(f"Время сортировки Python: {python_time:.4f} с")
    print(f"Полное время вызова C++ с передачей данных: {total_time:.4f} с")
    print(f"Результаты совпадают: {'да' if cpp_result == python_result else 'нет'}")


if __name__ == "__main__":
    main()
