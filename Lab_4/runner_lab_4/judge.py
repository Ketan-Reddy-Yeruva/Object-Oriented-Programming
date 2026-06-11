import os
import subprocess
import glob
import sys
import platform

SOURCE_FILE = "solution.cpp"
IN_DIR = "inputs"
OUT_DIR = "outputs"

if platform.system() == "Windows":
    EXECUTABLE = "solution.exe"
else:
    EXECUTABLE = "./solution"

def run_judge():
    out_name = EXECUTABLE.replace("./", "")
    compile_cmd = ["g++", "-O3", SOURCE_FILE, "-o", out_name]
    
    result = subprocess.run(compile_cmd)
    if result.returncode != 0:
        print("Compilation Failed!")
        return

    input_files = sorted(glob.glob(os.path.join(IN_DIR, "*.txt")))
    
    if not input_files:
        print(f"No files found in {IN_DIR}/ folder.")
        return

    print(f"Running tests...")
    print("-" * 30)
    
    passed_count = 0
    total_count = 0

    for in_path in input_files:
        filename = os.path.basename(in_path)
        case_num = "".join(filter(str.isdigit, filename))
        out_path = os.path.join(OUT_DIR, f"output{case_num}.txt")

        if not os.path.exists(out_path):
            continue

        total_count += 1
        
        with open(in_path, 'r') as f:
            in_data = f.read()
        with open(out_path, 'r') as f:
            expected = f.read().strip()

        try:
            proc = subprocess.run(
                [EXECUTABLE],
                input=in_data,
                text=True,
                capture_output=True,
                timeout=2
            )
            
            actual = proc.stdout.strip()

            if actual == expected:
                print(f"Test Case {case_num}: PASS")
                passed_count += 1
            else:
                print(f"Test Case {case_num}: FAIL")
        
        except subprocess.TimeoutExpired:
            print(f"Test Case {case_num}: TIMEOUT")
        except Exception:
            print(f"Test Case {case_num}: RUNTIME ERROR")

    print("-" * 30)
    print(f"Final Result: {passed_count}/{total_count} cases passed.")

if __name__ == "__main__":
    run_judge()