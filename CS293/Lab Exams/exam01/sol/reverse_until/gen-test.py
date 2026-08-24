#!/usr/bin/env python3
# coding: utf-8
import os
import random

# =========================
# Configuration variables
# =========================
SEED = 1234          # Global seed for reproducibility
start_t = 6               # First test index (inclusive)
end_t_exclusive = 10      # One past last index; generates test6 .. test9
N_MIN = 500                 # Minimum list length
N_MAX = 1000                # Maximum list length
V_MAX = 10000                # Values drawn uniformly from [0, V_MAX]
PRESENT_PROB = 2.0/3.0    # Probability x is chosen from the list (when n > 0)
ENSURE_UNIQUE = True      # Ensure x is unique in the list

# =========================
# Helper: transformation
# =========================
def reverse_until_x(arr, x):
    """
    Reverse the prefix up to and including the first occurrence of x.
    If x is not found, return arr unchanged.
    """
    try:
        idx = arr.index(x)
    except ValueError:
        return arr[:]
    return list(reversed(arr[:idx+1])) + arr[idx+1:]

# =========================
# Main generation
# =========================
def main():
    # Seed RNG
    random.seed(SEED)

    os.makedirs("./tests", exist_ok=True)

    for t in range(start_t, end_t_exclusive):
        tc_dir = f'./tests/test{t}'
        os.makedirs(tc_dir, exist_ok=True)

        input_path = f'{tc_dir}/input.txt'
        output_path = f'{tc_dir}/output.txt'
        print(f'Generating {input_path} and {output_path}')

        # Draw n
        n = random.randint(N_MIN, N_MAX)

        # Generate list values
        if n == 0:
            arr = []
            # For n == 0, choose x arbitrarily; by definition it's not in the list
            x = random.randint(0, V_MAX)
        else:
            # Start with random values
            arr = [random.randint(0, V_MAX) for _ in range(n)]

            # Decide whether x should be present
            choose_present = (random.random() < PRESENT_PROB)

            if choose_present:
                # Pick a value for x and ensure it appears exactly once
                # Strategy:
                # 1) Pick an x candidate (could be from array or fresh)
                # 2) Force exactly one occurrence by:
                #    - Removing all existing occurrences of x from arr
                #    - Inserting x at a random position
                # This guarantees uniqueness.
                
                x = random.randint(0, V_MAX)
                
                # Remove all occurrences of x
                
                arr = [v for v in arr if v != x]
                
                # If still too long (no x removed), trim randomly down to n-1
                while len(arr) > n - 1:
                    arr.pop(random.randrange(len(arr)))
                
                # If array shrank below n-1, pad with random values to reach length n-1
                while len(arr) < n - 1:
                    v = random.randint(0, V_MAX)
                    # Optionally allow duplicates of other values
                    # Just avoid accidentally creating x here
                    if v == x:
                        continue
                    arr.append(v)
                # Insert x at a random position to make length n and ensure exactly one x
                pos = random.randint(0, n - 1)
                arr.insert(pos, x)
            else:
                # Ensure x is NOT in the list
                x = random.randint(0, V_MAX)
                # Try to avoid x colliding with existing arr values
                tries = 0
                while x in arr and tries < 32:
                    x = random.randint(0, V_MAX)
                    tries += 1
                # If still collides (extremely unlikely), purge x from arr to keep uniqueness constraint sensible
                if ENSURE_UNIQUE:
                    arr = [v for v in arr if v != x]
                    # If we removed entries, refill to maintain length n with non-x values
                    while len(arr) < n:
                        v = random.randint(0, V_MAX)
                        if v == x:
                            continue
                        arr.append(v)

        # Compute expected output
        transformed = reverse_until_x(arr, x)

        # Write input.txt
        with open(input_path, 'w') as fin:
            fin.write(f"{x}\n")
            fin.write(f"{n}\n")
            for v in arr:
                fin.write(f"{v}\n")

        # Write output.txt: single line space-separated, or blank line for empty
        with open(output_path, 'w') as fout:
            if len(transformed) == 0:
                fout.write("\n")
            else:
                fout.write(" ".join(str(v) for v in transformed) + "\n")

if __name__ == "__main__":
    main()

