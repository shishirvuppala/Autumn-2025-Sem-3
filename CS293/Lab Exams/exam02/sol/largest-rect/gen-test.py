import os
import random
import subprocess

def generate_random_array(length, max_value):
  """
  Generates a list of random integers.
  """
  return [random.randint(0, max_value) for _ in range(length)]

def compile_cpp(source_files, executable_name):
    """
    Compiles the C++ source files using g++.
    """
    command = ['g++', '-std=c++17', '-o', executable_name] + source_files
    print(f"Compiling C++ code... \n> {' '.join(command)}")
    try:
        # check=True will raise an exception if compilation fails
        subprocess.run(command, check=True, capture_output=True, text=True)
        print("Compilation successful.")
        return True
    except FileNotFoundError:
        print("\nError: 'g++' command not found.")
        print("Please ensure you have g++ installed and it's in your system's PATH.")
        return False
    except subprocess.CalledProcessError as e:
        print("\nCompilation failed.")
        print("--- Compiler Error Output ---")
        print(e.stderr)
        return False

def create_and_run_test_case(test_index, length, max_value, executable_path):
    """
    Creates a test case folder, writes input, runs the C++ program,
    and captures its output.
    """
    # Define directory and file paths
    base_dir = "tests"
    test_dir = os.path.join(base_dir, f"test{test_index}")
    os.makedirs(test_dir, exist_ok=True)
    
    input_file_path = os.path.join(test_dir, "input.txt")
    output_file_path = os.path.join(test_dir, "output.txt")

    # Generate random data and write to input.txt
    random_list = generate_random_array(length, max_value)
    input_content = " ".join(map(str, random_list))
    with open(input_file_path, 'w') as f:
        f.write(input_content)

    # Run the compiled C++ program and capture its output
    try:
        with open(input_file_path, 'r') as stdin_file, open(output_file_path, 'w') as stdout_file:
            subprocess.run(
                [executable_path], 
                stdin=stdin_file, 
                stdout=stdout_file, 
                check=True,
                text=True
            )
        print(f"Successfully ran test{test_index} (Length: {length}, Max Value: {max_value})")
    except subprocess.CalledProcessError as e:
        print(f"Error running test{test_index}. Program exited with an error.")
        print(f"Stderr: {e.stderr}")

# --- Main Execution Block ---
if __name__ == "__main__":
    # --- Configuration ---
    CPP_SOURCES = ['main.cpp', 'largest-rect.cpp']
    EXECUTABLE_NAME = 'largest_rect_solver'
    
    test_case_configs = [
        {'length': 10, 'max_value': 50},
        {'length': 50, 'max_value': 100},
        {'length': 1000, 'max_value': 5000},
        {'length': 1000000, 'max_value': 1000000},
        {'length': 1, 'max_value': 100000},
        {'length': 1000000, 'max_value': 0}
    ]

    # 1. Compile the C++ program
    if compile_cpp(CPP_SOURCES, EXECUTABLE_NAME):
        # On Windows, the executable path might be 'solver.exe'
        executable_path = f'./{EXECUTABLE_NAME}'
        
        # 2. Generate and run test cases
        print(f"\nGenerating and running {len(test_case_configs)} test cases...")
        for i, config in enumerate(test_case_configs, start=1):
            create_and_run_test_case(
                test_index=i,
                length=config['length'],
                max_value=config['max_value'],
                executable_path=executable_path
            )

        # 3. (Optional) Clean up the executable file
        if os.path.exists(EXECUTABLE_NAME):
            os.remove(EXECUTABLE_NAME)
            print(f"\nCleaned up executable: {EXECUTABLE_NAME}")
            
        print("Done.")