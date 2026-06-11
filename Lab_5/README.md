# Student Verification Kit - Lab 5

This folder contains the materials needed for Lab 5.

## Contents
- `Assignment.pdf`: The problem statement.
- `testcases/`: Directory containing input and expected output for verification.
- `check.py`: A Python script to verify your code locally.

## Usage
### Linux / macOS
1. Place your C++ solution (e.g., `solution.cpp`) in this directory.
2. Run:
   ```bash
   chmod +x check.sh
   ./check.sh
   ```
   *Note: If a test fails, the `sandbox_XX` folder is kept for manual inspection of `stdout.txt` or generated CSVs.*

### Windows
1. Place your C++ solution (e.g., `solution.cpp`) in this directory.
2. Run `check.bat`.
   *Note: If a test fails, the `sandbox_XX` folder is kept for debugging.*

## Manual Verification
If a test fails, you can:
1. `cd` into the produced `sandbox_XX` folder.
2. Compare your output with the expected output in `testcases/Q1/output/` or `testcases/Q1/output_csv/`.

## Requirements
- `g++` (C++17)
- Bash or Command Prompt
