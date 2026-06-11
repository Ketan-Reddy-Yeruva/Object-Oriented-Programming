#!/bin/bash

# ==============================================================================
#                  Advanced Shell Script Autograder for APL
# ==============================================================================
#
# Description:
#   This script automates grading for multiple questions per student. It handles
#   a nested directory structure, compiles each question's submission, runs it
#   against corresponding test cases, creates detailed logs for each student,.
#
# Directory Structure:
#   Lab7x/
#   ├── check.sh         (This script)
#   ├── CKZXMOXX/        (Student's submission directory)
#   │   └── Q1.cpp
#   ├── testcases/
#   │   └── Q1/
#   │       ├── input/
#   │       │   └── input01.txt
#   │       └── output/ (Contains expected output)
#   │           └── output01.txt
#   └── actual_output/
#       └── Q1/
#           └── CKZXMOXX_output01.txt
#
# Output:
#   - A main 'actual_output' directory is created.
#   - Log files are still created inside each student's folder: CKZXMOXX/output/Q1/log.txt
#
# How to Run:
#   1. Set up the directory structure as described above.
#   2. Make the script executable: `chmod +x check.sh`
#   3. Run from the 'Lab7' directory: `./check.sh`
#   4. To grade only Question 1: `./check.sh 1`
#
# ==============================================================================

# --- Configuration ---
TESTCASES_DIR="testcases"
ACTUAL_OUTPUT_DIR="actual_output" 
GRADE_FILE="grade.csv"
COMPILER="g++"
COMPILER_FLAGS="-std=c++17 -O2"

# --- ANSI Color Codes ---
GREEN='\033[0;32m'
RED='\033[0;31m'
YELLOW='\033[1;33m'
CYAN='\033[0;36m'
NC='\033[0m' # No Color

# --- Grading Function ---
# This function contains the logic to grade a single student.
grade_student() {
    local student_dir=$1
    local questions=("${@:2}")
    local roll_number=$(basename "$student_dir")
    
    echo "=================================================="
    echo -e "${YELLOW}Grading submissions for: $roll_number${NC}"
    
    # This directory is for logs and executables
    local student_log_dir="./"

    for question in "${questions[@]}"; do
        echo -e "--- ${CYAN}[$roll_number] Grading Question: $question${NC} ---"
        
        local question_log_dir="$student_log_dir"
        
        local log_file="${question}_log.txt"
        echo "Log for $roll_number - Question $question" > "$log_file"

        local total_tests=0
        local passed_tests=0
        local submission_file=""
        local question_digits=$(echo "$question" | tr -dc '0-9')

        shopt -s nullglob
        for potential_file in "${student_dir}"*.cpp; do
            local base_name=$(basename "$potential_file" .cpp)
            local base_name_digits=$(echo "$base_name" | tr -dc '0-9')
            if [[ -n "$base_name_digits" && "$base_name_digits" == "$question_digits" ]]; then
                submission_file="$potential_file"
                break
            fi
        done
        shopt -u nullglob

        if [ -z "$submission_file" ]; then
            echo -e "   ${RED}[$roll_number] Submission not found for $question.${NC}"
            echo "Error: Submission file not found." >> "$log_file"
            continue
        fi

        local executable_file="$question_log_dir/${roll_number}_${question}_exec"
        echo "1. Compiling $submission_file..." >> "$log_file"
        echo -e "${CYAN}1. Compiling $submission_file...${NC}"
        
        if $COMPILER $COMPILER_FLAGS "$submission_file" -o "$executable_file" ; then
            echo "Compilation: SUCCESS" >> "$log_file"
            echo -e "${GREEN}Compilation: SUCCESS${NC}"
        else
            echo -e "   ${RED}[$roll_number] Compilation failed for $question.${NC}"
            echo "Compilation: FAILED" >> "$log_file"
            continue
        fi

        echo "2. Running test cases..." >> "$log_file"
        echo -e "${CYAN}2. Running test cases...${NC}"
        for input_file in "$TESTCASES_DIR/$question"/input/*.txt; do
            [ -f "$input_file" ] || continue
            total_tests=$((total_tests + 1))
            local test_case_name=$(basename "$input_file" .txt)
            
            local expected_output_file="$TESTCASES_DIR/$question/output/output${test_case_name#input}.txt"
            
            local student_actual_output_dir="$ACTUAL_OUTPUT_DIR/$question"
            mkdir -p "$student_actual_output_dir"

            local student_output_file="$student_actual_output_dir/${roll_number}_output${test_case_name#input}.txt"

            if [ ! -f "$expected_output_file" ]; then
                echo "${test_case_name}: SKIPPED - Expected output file missing" >> "$log_file"
                echo -e "${YELLOW}${test_case_name}: SKIPPED - Expected output file missing${NC}"
                continue
            fi

            timeout 2s ./"$executable_file" < "$input_file" > "$student_output_file"
            local exit_code=$?

            if [ $exit_code -eq 124 ]; then
                echo "${test_case_name}: FAILED (Timeout)" >> "$log_file"
                echo -e "${RED}${test_case_name}: FAILED (Timeout)${NC}"
            elif [ $exit_code -ne 0 ]; then
                echo "${test_case_name}: FAILED (Runtime Error - Exit Code: $exit_code)" >> "$log_file"
                echo -e "${RED}${test_case_name}: FAILED (Runtime Error - Exit Code: $exit_code)${NC}"
            else
                if diff -w -B "$student_output_file" "$expected_output_file" > /dev/null; then
                    echo "${test_case_name}: PASSED" >> "$log_file"
                    echo -e "${GREEN}${test_case_name}: PASSED${NC}"
                    passed_tests=$((passed_tests + 1))
                else
                    echo "${test_case_name}: FAILED (Wrong Answer)" >> "$log_file"
                    echo -e "${RED}${test_case_name}: FAILED (Wrong Answer)${NC}"
                fi
            fi
        done
        
        rm -f "$executable_file"

        echo "=================================================="
        echo -e "${CYAN}Total Cases: ${total_tests}${NC}"
        echo -e "${GREEN}Passed: ${passed_tests}${NC}"
        echo -e "${RED}Failed: $((total_tests - passed_tests))${NC}"
        echo "=================================================="
    done
}

# --- Initial Setup ---
echo "Starting autograder..."
mkdir -p "$ACTUAL_OUTPUT_DIR"

questions=()
shopt -s nullglob
question_dirs=("$TESTCASES_DIR"/*/)
shopt -u nullglob

# if [ ${#question_dirs[@]} -eq 0 ]; then
#     echo -e "${RED}Error: No question directories found in '$TESTCASES_DIR'. Please check your setup.${NC}"
#     exit 1
# fi

# for q_dir in "${question_dirs[@]}"; do
#     questions+=("$(basename "$q_dir")")
# done

# --- Argument Parsing and Question Selection ---
if [ "$#" -eq 0 ]; then
    # No arguments provided, so find all question directories
    echo -e "${CYAN}Grading all available questions...${NC}"
    shopt -s nullglob
    question_dirs=("$TESTCASES_DIR"/*/)
    shopt -u nullglob

    if [ ${#question_dirs[@]} -eq 0 ]; then
        echo -e "${RED}Error: No question directories found in '$TESTCASES_DIR'. Please check your setup.${NC}"
        exit 1
    fi

    for q_dir in "${question_dirs[@]}"; do
        questions+=("$(basename "$q_dir")")
    done

elif [ "$#" -eq 1 ]; then
    # One argument provided, grade only that question
    Q_TO_GRADE="Q$1"
    if [ ! -d "$TESTCASES_DIR/$Q_TO_GRADE" ]; then
        echo -e "${RED}Error: Test case directory for '$Q_TO_GRADE' not found in '$TESTCASES_DIR'.${NC}"
        exit 1
    fi
    echo -e "${CYAN}Grading only Question: $Q_TO_GRADE${NC}"
    questions=("$Q_TO_GRADE")

else
    # Too many arguments
    echo -e "${YELLOW}Usage: $0 [question_number]${NC}"
    echo "Example to run only Q1: $0 1"
    echo "Run without arguments to grade all questions."
    exit 1
fi


# --- Main Grading Loop ---
for student_dir in */; do
    # Skip non-submission directories
    if [[ "$student_dir" == "$TESTCASES_DIR/" || "$student_dir" == "$ACTUAL_OUTPUT_DIR/" ]]; then
        continue
    fi
    
    # Skip if it's not a directory or doesn't contain any .cpp files
    if ! [ -d "${student_dir}" ] || ! compgen -G "${student_dir}/*.cpp" > /dev/null; then
        continue
    fi

    grade_student "$student_dir" "${questions[@]}"
done

echo "=================================================="
echo -e "${GREEN}Grading complete. Student outputs are in '$ACTUAL_OUTPUT_DIR'.${NC}"
echo -e "${GREEN}Detailed logs are named as Q#_log.txt.${NC}"
echo "=================================================="

