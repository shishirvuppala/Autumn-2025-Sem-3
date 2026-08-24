#!/usr/bin/env python3
import os
import random
import operator
from collections import deque

# ==============================
# CONFIGURATION
# ==============================
TESTS_FOLDER = "tests"
START_INDEX = 7
min_sizes = [7, 15, 31, 63, 127]
SEED = 1234
random.seed(SEED)

# --- Operators and operands ---
operators = ['+', '-', '*', '/']
operands = [str(i) for i in range(1, 10)]

op_func = {
    '+': operator.add,
    '-': operator.sub,
    '*': operator.mul,
    '/': operator.truediv
}

# --- Generate random valid prefix expression ---
def generate_valid_prefix(min_size):
    def helper(tokens_needed):
        if tokens_needed == 1:
            return [random.choice(operands)]
        if tokens_needed == 2:
            left_tokens, right_tokens = 1, 1
        else:
            left_tokens = random.randint(1, tokens_needed - 2)
            right_tokens = tokens_needed - 1 - left_tokens
        op = random.choice(operators)
        left_expr = helper(left_tokens)
        right_expr = helper(right_tokens)
        return [op] + left_expr + right_expr

    while True:
        expr = helper(min_size)
        if len(expr) >= min_size:
            return expr

# --- Evaluate prefix expression ---
def evaluate_prefix(expr):
    stack = []
    for token in reversed(expr):
        if token in operators:
            a = stack.pop()
            b = stack.pop()
            # Avoid division by zero
            if token == '/' and b == 0:
                b = 1
            stack.append(op_func[token](a, b))
        else:
            stack.append(float(token))
    return stack[0]

# --- Tree node ---
class TreeNode:
    def __init__(self, val):
        self.val = val
        self.left = None
        self.right = None

# --- Build tree from prefix ---
def build_tree_from_prefix(prefix):
    def helper(index):
        if index >= len(prefix):
            return None, index
        node = TreeNode(prefix[index])
        index += 1
        if prefix[index-1] in operators:
            node.left, index = helper(index)
            node.right, index = helper(index)
        return node, index
    root, _ = helper(0)
    return root

# --- Convert tree to level-order list ---
def tree_to_level_order(root):
    if not root:
        return []

    result = []
    queue = deque([root])

    while queue:
        level_size = len(queue)
        level_values = []
        all_null = True

        for _ in range(level_size):
            node = queue.popleft()
            if node:
                all_null = False
                level_values.append(node.val)
                queue.append(node.left)
                queue.append(node.right)
            else:
                level_values.append('null')
                queue.append(None)
                queue.append(None)

        result.extend(level_values)

        # 🚨 If the entire level is null, stop processing further
        if all_null:
            break

    # 🚿 Remove trailing nulls (extra ones at the bottom)
    while result and result[-1] == 'null':
        result.pop()

    return result


# --- Write test files ---
def write_test(test_dir, level_order, evaluated_result):
    os.makedirs(test_dir, exist_ok=True)
    input_file = os.path.join(test_dir, "input.txt")
    output_file = os.path.join(test_dir, "output.txt")

    # Write each token on a new line
    with open(input_file, "w") as f_in:
        for token in level_order:
            f_in.write(token + '\n')

    # Write the evaluated result
    with open(output_file, "w") as f_out:
        f_out.write(f"{evaluated_result:.4f}\n")


# --- Generate tests ---
index = START_INDEX
for min_size in min_sizes:
    prefix_expr = generate_valid_prefix(min_size)
    evaluated_result = evaluate_prefix(prefix_expr)
    root = build_tree_from_prefix(prefix_expr)
    #print(prefix_expr)
    #print(evaluated_result)
    level_order = tree_to_level_order(root)

    test_dir = os.path.join(TESTS_FOLDER, f"test{index}")
    write_test(test_dir, level_order, evaluated_result)

    print(f"Generated test{index}: min_size={min_size}, tokens={len(prefix_expr)}")
    index += 1
