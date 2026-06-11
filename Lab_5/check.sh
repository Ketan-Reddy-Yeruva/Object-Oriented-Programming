#!/bin/bash

QNO="Q1"
TIMEOUT=2
SOURCE_FILE=$(ls *.cpp 2>/dev/null | head -n 1)

if [ -z "$SOURCE_FILE" ]; then
    echo "Error: No .cpp file found in the current directory."
    exit 1
fi

ROLL=$(grep "YOUR_ROLL_NUMBER" "$SOURCE_FILE" | grep -oE 'CS[0-9A-Z]+' | head -n 1)
if [ -z "$ROLL" ]; then
    ROLL="STUDENT"
fi

EXECUTABLE="./submission.out"

echo "--- Compiling $SOURCE_FILE ---"
g++ "$SOURCE_FILE" -std=c++17 -o "$EXECUTABLE"
if [ $? -ne 0 ]; then
    echo "Error: Compilation failed."
    exit 1
fi
echo -e "Compilation successful.\n"

PASSED=0
TOTAL=0

TEST_FILES=$(ls testcases/$QNO/input/input*.txt 2>/dev/null | sort)
ABS_EXECUTABLE=$(realpath "$EXECUTABLE")
ABS_TESTCASES=$(realpath "testcases")

for TESTCASE in $TEST_FILES; do
    TOTAL=$((TOTAL + 1))
    ABS_TESTCASE=$(realpath "$TESTCASE")
    TEST_FILENAME=$(basename "$TESTCASE")
    TEST_NUM=$(echo "$TEST_FILENAME" | grep -oE '[0-9]+')
    EXPECTED_FILENAME="${TEST_FILENAME/input/output}"
    
    FIRST_LINE=$(head -n 1 "$TESTCASE" | tr -d '\r')
    IS_CSV=false
    if [ "$FIRST_LINE" == "P3" ]; then
        IS_CSV=true
    fi

    SANDBOX="sandbox_$TEST_NUM"
    if [ -d "$SANDBOX" ]; then rm -rf "$SANDBOX"; fi
    mkdir -p "$SANDBOX"
    cp "$ABS_EXECUTABLE" "$SANDBOX/submission.out"
    
    INPUT_CSV_DIR="$ABS_TESTCASES/$QNO/input_csv"
    if [ -d "$INPUT_CSV_DIR" ]; then
        mkdir -p "$SANDBOX/testcases/$QNO/input_csv"
        cp "$INPUT_CSV_DIR"/*.csv "$SANDBOX/testcases/$QNO/input_csv/" 2>/dev/null
    fi

    if [ "$IS_CSV" = true ]; then
        mkdir -p "$SANDBOX/actual_output/$QNO/CSV/$ROLL"
    fi

    TIMEOUT_CMD=""
    if command -v timeout &> /dev/null; then
        TIMEOUT_CMD="timeout $TIMEOUT"
    elif command -v gtimeout &> /dev/null; then
        TIMEOUT_CMD="gtimeout $TIMEOUT"
    fi

    (
        cd "$SANDBOX"
        $TIMEOUT_CMD ./submission.out < "$ABS_TESTCASE" > stdout.txt 2> stderr.txt
    )
    EXIT_CODE=$?

    VERDICT="Wrong Answer"
    if [ $EXIT_CODE -eq 124 ] || [ $EXIT_CODE -eq 143 ]; then
        VERDICT="Time Limit Exceeded"
    elif [ $EXIT_CODE -ne 0 ]; then
        VERDICT="Runtime Error"
    elif [ "$IS_CSV" = true ]; then
        EXPECTED_CSV="$ABS_TESTCASES/$QNO/output_csv/${EXPECTED_FILENAME/.txt/.csv}"
        ACTUAL_CSV=$(find "$SANDBOX" -name "*.csv" | grep -v "input_csv" | head -n 1)
        
        if [ -z "$ACTUAL_CSV" ]; then
            VERDICT="Wrong Answer (No CSV generated)"
        else
            diff -wB "$ACTUAL_CSV" "$EXPECTED_CSV" &>/dev/null
            if [ $? -eq 0 ]; then
                VERDICT="PASSED"
                PASSED=$((PASSED + 1))
            fi
        fi
    else
        EXPECTED_STDOUT="$ABS_TESTCASES/$QNO/output/$EXPECTED_FILENAME"
        diff -wB "$SANDBOX/stdout.txt" "$EXPECTED_STDOUT" &>/dev/null
        if [ $? -eq 0 ]; then
            VERDICT="PASSED"
            PASSED=$((PASSED + 1))
        fi
    fi

    echo "Test $TEST_NUM: $VERDICT"
    
    if [ "$VERDICT" == "PASSED" ]; then
        rm -rf "$SANDBOX"
    else
        echo "  [!] Results preserved in $SANDBOX/ for manual inspection."
        if [ "$IS_CSV" = false ] && [ "$VERDICT" == "Wrong Answer" ]; then
            echo "  [!] Differences (Actual vs Expected):"
            diff -y --suppress-common-lines "$SANDBOX/stdout.txt" "$ABS_TESTCASES/$QNO/output/$EXPECTED_FILENAME" | head -n 5
            echo "      ..."
        fi
    fi
done

echo -e "\n--- Results: $PASSED/$TOTAL Passed ---"
rm -f "$EXECUTABLE"
