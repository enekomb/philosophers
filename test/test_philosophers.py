"""Runs several dinners at once and follows what the philosophers say, to check that nobody breaks the rules.

Usage: make test
"""

import pathlib
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

PROGRAM = pathlib.Path(__file__).parent.parent / "philo"
SECONDS_WITHOUT_LIMIT = 4
SECONDS_TO_EAT_ALL = 15
MAX_DELAY_OF_A_DEATH = 10
INVALID_ARGUMENTS = [
    "",
    "5 800 200",
    "0 800 200 200",
    "201 800 200 200",
    "5 -800 200 200",
    "5 800 200 200 x",
    "5 800 200 200 0",
    "5 99999999999 200 200",
    "5 800 200 200 7 7",
]
# Arguments, who dies and when. Without a death they go on until all have eaten, or until time runs out.
DINNERS = [
    ("1 800 200 200", 800),
    ("4 310 200 100", 310),
    ("4 200 205 200", 200),
    ("5 100 200 100000", 100),
    ("2 410 200 200", None),
    ("4 410 200 200", None),
    ("5 800 200 200", None),
    ("5 550 200 200", None),
    ("5 800 200 200 7", None),
    ("3 610 200 80 5", None),
    ("20 410 200 200 6", None),
    ("199 800 200 200 4", None),
    ("200 410 200 200 4", None),
]


def run(arguments, seconds=SECONDS_TO_EAT_ALL):
    """Returns how it ended and what was said, as (time, philosopher, action)."""
    try:
        result = subprocess.run([PROGRAM, *arguments.split()], capture_output=True, timeout=seconds)
        code, output = result.returncode, result.stdout
    except subprocess.TimeoutExpired as expired:
        code, output = None, expired.stdout or b""
    lines = [line.split(" ", 2) for line in output.decode().split("\n")[:-1]]
    return code, [(int(time), int(philosopher), action) for time, philosopher, action in lines]


def check_forks(said, philosophers, time_to_eat):
    """Nobody eats while a neighbour is eating, and it always takes two forks."""
    eating_until = {}
    forks = dict.fromkeys(range(1, philosophers + 1), 0)
    for time, philosopher, action in said:
        if action == "has taken a fork":
            forks[philosopher] += 1
        elif action == "is eating":
            assert forks[philosopher] == 2, f"{philosopher} eats with {forks[philosopher]} forks"
            forks[philosopher] = 0
            for neighbour in (philosopher % philosophers + 1, (philosopher - 2) % philosophers + 1):
                assert eating_until.get(neighbour, 0) <= time, f"{philosopher} and {neighbour} eat at once"
            eating_until[philosopher] = time + time_to_eat


def check_dinner(arguments, death):
    philosophers, _, time_to_eat, _, *meals = map(int, arguments.split())
    code, said = run(arguments, SECONDS_TO_EAT_ALL if meals or death else SECONDS_WITHOUT_LIMIT)
    times = [time for time, _, _ in said]
    deaths = [time for time, _, action in said if action == "died"]
    assert times == sorted(times), "the times go backwards"
    check_forks(said, philosophers, time_to_eat)
    if death:
        assert code == 0 and len(deaths) == 1 and said[-1][2] == "died", f"it had to end with one death: {said[-3:]}"
        assert death <= deaths[0] <= death + MAX_DELAY_OF_A_DEATH, f"death at {deaths[0]}, not at {death}"
        return f"dies at {deaths[0]} ms"
    assert not deaths, f"somebody has died: {said[-1]}"
    if not meals:
        assert code is None, "it ended without a reason"
        return f"nobody dies in {SECONDS_WITHOUT_LIMIT} s"
    eaten = [sum(1 for _, who, action in said if who == number and action == "is eating")
             for number in range(1, philosophers + 1)]
    assert code == 0 and min(eaten) >= meals[0], f"somebody has eaten only {min(eaten)} times"
    return f"everybody has eaten {meals[0]} times"


def main():
    for arguments in INVALID_ARGUMENTS:
        code, said = run(arguments)
        assert code == 1 and not said, f"these arguments are not valid: {arguments}"
    print("OK: invalid arguments")
    failures = 0
    with ThreadPoolExecutor(3) as pool:
        results = [(arguments, pool.submit(check_dinner, arguments, death)) for arguments, death in DINNERS]
    for arguments, result in results:
        error = result.exception()
        failures += error is not None
        print(f"KO: {arguments}: {error}" if error else f"OK: {arguments}: {result.result()}")
    print(f"{failures} failures")
    return failures > 0


if __name__ == "__main__":
    sys.exit(main())
