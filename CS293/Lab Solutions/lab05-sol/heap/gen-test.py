#!/usr/bin/env python3
import os
import random
from pathlib import Path
import subprocess

# ==============================
# CONFIGURATION
# ==============================
TESTS_FOLDER = "tests"
START_INDEX = 4             # start generating tests from test4
NUM_MEDIUM = 5
NUM_LARGE = 1
MEDIUM_RANGE = (50, 100)      # number of elements for medium testcases
LARGE_RANGE = (100000, 200000)  # number of elements for large testcase
VALUE_RANGE = (1, 100000)    # values of elements
SEED = 1234

HEAP_EXEC = "./heap"  # path to your compiled C++ program

# ==============================
# TEST GENERATION
# ==============================
def generate_testcase(test_index, size_range, rng):
    num_elements = rng.randint(*size_range)
    elements = [rng.randint(*VALUE_RANGE) for _ in range(num_elements)]

    test_dir = Path(TESTS_FOLDER) / f"test{test_index}"
    test_dir.mkdir(parents=True, exist_ok=True)

    # write input.txt
    input_file = test_dir / "input.txt"
    with open(input_file, "w") as fh:
        fh.write(f"{num_elements}\n")
        for e in elements:
            fh.write(f"{e}\n")

    # run the C++ heap program and capture output
    output_file = test_dir / "output.txt"
    with open(output_file, "w") as fh:
        subprocess.run([HEAP_EXEC], stdin=open(input_file, "r"), stdout=fh)

    print(f"Generated test {test_index} with {num_elements} elements and filled output.txt")

# ==============================
# MAIN
# ==============================
def main():
    rng = random.Random(SEED)
    Path(TESTS_FOLDER).mkdir(parents=True, exist_ok=True)

    test_index = START_INDEX
    # medium testcases
    for _ in range(NUM_MEDIUM):
        generate_testcase(test_index, MEDIUM_RANGE, rng)
        test_index += 1

    # large testcase
    for _ in range(NUM_LARGE):
        generate_testcase(test_index, LARGE_RANGE, rng)
        test_index += 1

    print(f"Generated {NUM_MEDIUM} medium and {NUM_LARGE} large heap testcases in '{TESTS_FOLDER}' starting from test{START_INDEX}")

if __name__ == "__main__":
    main()

