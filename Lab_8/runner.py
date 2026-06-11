import os
import sys
import subprocess
import time
import argparse

def compile_code(source_file, exec_name):
    print("Compiling", source_file, "...")
    start_t = time.time()
    res = subprocess.run(
        ["g++", "-std=c++17", "-O2", source_file, "-o", exec_name],
        capture_output=True,
        text=True
    )
    if res.returncode != 0:
        print("Compile err!")
        print(res.stderr)
        return False
    print(f"Compiled in {time.time() - start_t:.2f}s")
    return True

def run_tests(test_dir, exec_name, time_limit):
    input_dir = os.path.join(test_dir, "Q1", "input")
    output_dir = os.path.join(test_dir, "Q1", "output")
    
    if not os.path.exists(input_dir) or not os.path.exists(output_dir):
        return None
        
    print(f"\n--- Running {test_dir} ---")
    
    passed = 0
    failed = 0
    tle = 0
    
    files = [f for f in os.listdir(input_dir) if f.startswith('input')]
    files.sort(key=lambda x: int(''.join(filter(str.isdigit, x))) if any(c.isdigit() for c in x) else x)
    
    if not files:
        return None

    for i, in_file in enumerate(files):
        num = ''.join(filter(str.isdigit, in_file))
        out_file = f"output{num}.txt"
        
        in_path = os.path.join(input_dir, in_file)
        out_path = os.path.join(output_dir, out_file)
        
        if not os.path.exists(out_path):
            continue
            
        with open(in_path, 'r') as f:
            inp = f.read()
            
        with open(out_path, 'r') as f:
            exp = f.read()
            
        try:
            t_limit = time_limit * 2 if i == 0 else time_limit
            start_t = time.time()
            res = subprocess.run(
                [f"./{exec_name}"], 
                input=inp, 
                capture_output=True, 
                text=True, 
                timeout=t_limit
            )
            elapsed = time.time() - start_t
            
            out_norm = ' '.join(res.stdout.split())
            exp_norm = ' '.join(exp.split())
                
            if out_norm == exp_norm:
                print(f"Test {num}: PASS ({elapsed:.3f}s)")
                passed += 1
            else:
                print(f"Test {num}: FAIL ({elapsed:.3f}s)")
                failed += 1
                os.makedirs("failed_outputs", exist_ok=True)
                with open(os.path.join("failed_outputs", f"{test_dir}_out_{num}.txt"), "w") as err_f:
                    err_f.write(res.stdout)
                
        except subprocess.TimeoutExpired:
            print(f"Test {num}: TLE")
            tle += 1
            
    return {"pass": passed, "fail": failed, "tle": tle, "total": len(files)}

def main():
    parser = argparse.ArgumentParser()
    # parser.add_argument("--source", default="solution.cpp")
    parser.add_argument("--source", default="ok.cpp")
    parser.add_argument("--public", action="store_true")
    parser.add_argument("--private", action="store_true")
    parser.add_argument("--timeout", type=float, default=2.0)
    args = parser.parse_args()
    
    exe = "sol_exe"
    
    if not os.path.exists(args.source):
        return
        
    if not compile_code(args.source, exe):
        return
        
    try:
        results = {}
        
        if not args.private:
            r = run_tests("public_tests", exe, args.timeout)
            if r: results["public"] = r
                
        if not args.public:
            r = run_tests("private_tests", exe, args.timeout)
            if r: results["private"] = r
                
        print("\nSummary:")
        for k, v in results.items():
            print(f"{k}: {v['pass']}/{v['total']}")
            
    finally:
        if os.path.exists(exe):
            os.remove(exe)

if __name__ == "__main__":
    main()
