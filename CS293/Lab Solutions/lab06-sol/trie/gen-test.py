#!/usr/bin/env python3
import os
import random
import string
from pathlib import Path
import subprocess

# ==============================
# CONFIGURATION
# ==============================
TESTS_FOLDER = "tests"
START_INDEX = 8             # start generating tests from test8
MEDIUM_RANGE = (50, 100)    # number of words for medium testcases
LARGE_RANGE = (1000, 2000)  # number of words for large testcase
SEED = 1234
TRIE_EXEC = "./trie"        # path to compiled trie executable

random.seed(SEED)

# ==============================
# Helper Functions
# ==============================
def random_word(min_len=3, max_len=10):
    length = random.randint(min_len, max_len)
    return ''.join(random.choices(string.ascii_lowercase, k=length))

def generate_unique_words(n):
    words = set()
    while len(words) < n:
        words.add(random_word())
    return list(words)

def generate_test_file(filename, mode, n_words):
    words = generate_unique_words(n_words)
    search_words = []

    if mode == 0:
        # Mode 0: search queries
        num_queries = max(1, n_words // 5)
        search_words = random.sample(words, min(len(words), num_queries))
        for _ in range(num_queries):
            search_words.append(random_word())
        random.shuffle(search_words)

    else:
        # Mode 1: autocomplete queries
        num_queries = min(5, n_words // 10 + 1)
        for _ in range(num_queries):
            if random.random() < 0.7:
                # valid prefix
                w = random.choice(words)
                prefix_len = random.randint(0, max(1, len(w)-1))
                search_words.append(w[:prefix_len])
            else:
                # non-existent prefix
                prefix_len = random.randint(1, 3)
                while True:
                    prefix = random_word(prefix_len, prefix_len)
                    if not any(word.startswith(prefix) for word in words):
                        search_words.append(prefix)
                        break

    # Write input file
    with open(filename, 'w') as f:
        f.write(f"{mode}\n")
        f.write(f"{n_words}\n")
        for w in words:
            f.write(f"{w}\n")
        f.write(f"{len(search_words)}\n")
        for q in search_words:
            f.write(f"{q}\n")

    return words, search_words

def generate_test_case(index, mode, n_words):
    input_file = os.path.join(TESTS_FOLDER, f"test{index}/input.txt")
    output_file = os.path.join(TESTS_FOLDER, f"test{index}/output.txt")
    Path(os.path.dirname(input_file)).mkdir(parents=True, exist_ok=True)

    # Generate input
    generate_test_file(input_file, mode, n_words)

    # Run trie executable to generate output
    try:
        with open(input_file, 'r') as fin, open(output_file, 'w') as fout:
            subprocess.run([TRIE_EXEC], stdin=fin, stdout=fout, check=True)
    except subprocess.CalledProcessError as e:
        print(f"Error running trie executable for test{index}: {e}")

# ==============================
# Generate Test Cases
# ==============================
Path(TESTS_FOLDER).mkdir(parents=True, exist_ok=True)
index = START_INDEX

# Mode 0 tests: 2 medium, 1 large
for n_words in [random.randint(*MEDIUM_RANGE) for _ in range(2)] + [random.randint(*LARGE_RANGE)]:
    generate_test_case(index, mode=0, n_words=n_words)
    index += 1

# Mode 1 tests: 2 medium, 1 large
for n_words in [random.randint(*MEDIUM_RANGE) for _ in range(2)] + [random.randint(*LARGE_RANGE)]:
    generate_test_case(index, mode=1, n_words=n_words)
    index += 1

print("Random test cases with outputs generated successfully!")
