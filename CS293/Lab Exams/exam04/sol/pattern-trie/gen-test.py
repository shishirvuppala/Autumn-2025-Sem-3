import os
import random
import string

# ==============================
# CONFIGURATION
# ==============================
TESTS_FOLDER = "tests"
START_INDEX = 9  # start generating tests from test9

TESTS_PER_SIZE = 3  # number of tests per size

# Pattern count ranges per size
PATTERN_RANGES = {
    "small": (10, 40),
    "medium": (50, 100),
    "large": (500, 1000)
}

# Approximate text lengths per size
TEXT_LENGTHS = {
    "small": 50,
    "medium": 200,
    "large": 500
}

SEED = 1234
random.seed(SEED)
# ==============================


# -------- Helper: random lowercase string --------
def random_word(min_len=2, max_len=6):
    """Generate a random lowercase string."""
    length = random.randint(min_len, max_len)
    return "".join(random.choices(string.ascii_lowercase, k=length))


# -------- Core simulation of pattern matching --------
def simulate_matches(text, patterns):
    """Simulate the longest prefix matching exactly like Trie."""
    trie = {}
    END = "_end_"

    for pat in patterns:
        node = trie
        for ch in pat:
            node = node.setdefault(ch, {})
        node[END] = len(pat)

    result = []
    i = 0
    while i < len(text):
        node = trie
        longest = ""
        max_len = 0
        j = i
        while j < len(text) and text[j] in node:
            node = node[text[j]]
            if END in node:
                longest = text[i:j + 1]
                max_len = node[END]
            j += 1

        if max_len > 0:
            result.append(longest)
            i += max_len
        else:
            i += 1

    return result


# -------- Test generator --------
def generate_testcase(index, num_patterns, text_length):
    patterns = list({random_word() for _ in range(num_patterns)})

    # Build random text with embedded patterns
    text_parts = []
    for _ in range(text_length):
        if random.random() < 0.4 and patterns:
            text_parts.append(random.choice(patterns))
        else:
            text_parts.append(random_word(1, 2))
    text = "".join(text_parts)[: text_length * 2]

    matches = simulate_matches(text, patterns)

    # Create folder
    test_dir = os.path.join(TESTS_FOLDER, f"test{index}")
    os.makedirs(test_dir, exist_ok=True)

    # Write input.txt
    with open(os.path.join(test_dir, "input.txt"), "w") as f:
        f.write(f"{len(patterns)}\n")
        for p in patterns:
            f.write(p + "\n")
        f.write(text + "\n")

    # Write output.txt
    with open(os.path.join(test_dir, "output.txt"), "w") as f:
        for m in matches:
            f.write(m + "\n")

    print(f"✅ test{index}: {len(patterns)} patterns, text len={len(text)}")


# -------- Main --------
def main():
    os.makedirs(TESTS_FOLDER, exist_ok=True)
    idx = START_INDEX
    total = 0

    for size in ["small", "medium", "large"]:
        pat_range = PATTERN_RANGES[size]
        text_len = TEXT_LENGTHS[size]

        for _ in range(TESTS_PER_SIZE):
            n = random.randint(*pat_range)
            generate_testcase(idx, n, text_len)
            idx += 1
            total += 1

    print(f"\n🎯 Generated {total} tests ({TESTS_PER_SIZE} per size group).")


if __name__ == "__main__":
    main()
