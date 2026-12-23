import math


def add(a, b):
    return a + b


def divide(a, b):
    if b == 0:
        raise ValueError("division_by_zero")
    quotient = abs(a) // abs(b)
    return quotient if (a < 0) == (b < 0) else -quotient


def fibonacci(n):
    if not 0 <= n <= 92:
        raise ValueError("out_of_range")
    previous, current = 1, 0
    for _ in range(n):
        previous, current = current, previous + current
    return current


def count_primes(limit):
    if limit > 100_000_000:
        raise ValueError("out_of_range")
    if limit < 2:
        return 0
    composite = bytearray(limit + 1)
    count = 0
    for i in range(2, limit + 1):
        if composite[i]:
            continue
        count += 1
        for j in range(i * i, limit + 1, i):
            composite[j] = 1
    return count


OPERATIONS = {
    "sum": (add, 2),
    "div": (divide, 2),
    "gcd": (math.gcd, 2),
    "fib": (fibonacci, 1),
    "primes": (count_primes, 1),
}


def solve(task):
    try:
        name, *raw_args = task.split()
        function, args_count = OPERATIONS[name]
        args = [int(arg) for arg in raw_args]
    except (KeyError, ValueError):
        return "ERROR", "bad_task"
    if len(args) != args_count:
        return "ERROR", "bad_task"
    try:
        return "OK", str(function(*args))
    except ValueError as error:
        return "ERROR", str(error)
