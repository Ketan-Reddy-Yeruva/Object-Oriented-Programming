#!/bin/bash

# --- Configuration ---
# SERVER_URL="http://localhost:8000"
SERVER_URL="http://10.21.225.71:8000"

# --- Evaluation Configuration ---
TOTAL_QUESTIONS=1
# FULL_MARKS=(20 30 20)
# TOTAL_FULL_MARKS=70

total_obtained_marks=0

# --- Source Student Configuration ---
if [ ! -f "config.sh" ]; then
    echo -e "${RED}ERROR: Configuration file 'config.sh' not found.${NC}"
    echo "Please create 'config.sh' and set your ROLL_NO."
    exit 1
fi
source ./config.sh

# --- Colors for better output ---
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[0;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# --- Pre-flight Checks ---
if [ -z "$ROLL_NO" ] || [ "$ROLL_NO" == "YOUR_ROLL_NUMBER" ]; then
    echo -e "${RED}ERROR: ROLL_NO is not set in 'config.sh'. Please edit the file.${NC}"
    exit 1
fi

if ! command -v curl &> /dev/null; then
    echo -e "${RED}ERROR: 'curl' is not installed. Please install it to continue.${NC}"
    exit 1
fi

if ! command -v jq &> /dev/null; then
    echo -e "${RED}ERROR: 'jq' is not installed. Please install it to continue.${NC}"
    echo "Installation example:"
    echo "  - Ubuntu/Debian: sudo apt-get install jq"
    exit 1
fi


# --- Main Function to Process a Single Question ---
# Usage: process_question <question_number>
process_question() {
    local Q_NO_NUM=$1
    local Q_NO="Q${Q_NO_NUM}"
    local FILE_PATH="./${ROLL_NO}/${Q_NO}.cpp"
    # Get full marks for the current question from the array (0-indexed)
    local QUESTION_FULL_MARKS=${FULL_MARKS[$((Q_NO_NUM - 1))]}

    # Check if the file exists
    if [ ! -f "$FILE_PATH" ]; then
        echo -e "${RED}ERROR: File not found at '$FILE_PATH'${NC}"
        return 1 # Return with an error code
    fi

    # --- Step 1: Submit the solution ---
    echo -e "${BLUE}Submitting solution for Roll: ${ROLL_NO}, Q: ${Q_NO}...${NC}"

    local SUBMIT_RESPONSE=$(curl -s -X POST \
      -F "roll=${ROLL_NO}" \
      -F "file=@${FILE_PATH}" \
      "${SERVER_URL}/submit/${Q_NO}")

    local TASK_ID=$(echo "$SUBMIT_RESPONSE" | jq -r '.taskid')

    if [ -z "$TASK_ID" ] || [ "$TASK_ID" == "null" ]; then
        echo -e "${RED}Failed to submit. Server response:${NC}"
        echo "$SUBMIT_RESPONSE" | jq '.'
        return 1
    fi

    echo -e "${GREEN}Submission successful! Task ID: ${TASK_ID}${NC}\n"

    # --- Step 2: Poll for the result ---
    echo -en "${BLUE}Waiting for results....${NC}"
    local STATUS_RESPONSE
    while true; do
        STATUS_RESPONSE=$(curl -s "${SERVER_URL}/task-status/${TASK_ID}")
        local TASK_STATUS=$(echo "$STATUS_RESPONSE" | jq -r '.status')

        if [ "$TASK_STATUS" != "PENDING" ]; then
            echo -e "\n${GREEN}Task has completed with status: $TASK_STATUS${NC}"
            break
        fi
        
        echo -n "."
        sleep 2
    done

    # --- Step 3: Process and display the final result ---
    echo -e "\n${BLUE}--- Final Result for ${Q_NO} ---${NC}"
    local TASK_STATUS=$(echo "$STATUS_RESPONSE" | jq -r '.status')

    if [ "$TASK_STATUS" != "SUCCESS" ]; then
        echo -e "${RED}The task failed to execute on the server.${NC}"
        echo "Server Response:"
        echo "$STATUS_RESPONSE" | jq '.'
        return 1
    fi

    local FINAL_RESULT=$(echo "$STATUS_RESPONSE" | jq '.result')
    local APP_STATUS=$(echo "$FINAL_RESULT" | jq -r '.status')

    if [[ "$APP_STATUS" == *"Compilation Error"* ]]; then
        echo -e "${RED}An error occurred during evaluation: ${APP_STATUS}${NC}"
        echo "Details:"
        echo "$FINAL_RESULT" | jq -r '.details'

    elif [ "$APP_STATUS" == "Finished" ]; then
        echo -e "${GREEN}Evaluation finished successfully!${NC}"

        local PASSED_COUNT=$(echo "$FINAL_RESULT" | jq -r '.passed')
        local FAILED_COUNT=$(echo "$FINAL_RESULT" | jq -r '.failed')
        local OBTAINED_MARKS=$(echo "$FINAL_RESULT" | jq -r '.marks')
        local QUESTION_FULL_MARKS=$(echo "$FINAL_RESULT" | jq -r '.full')
        
        # Add obtained marks to the global total
        # total_obtained_marks=$((total_obtained_marks + OBTAINED_MARKS))

        echo -e "\n${BLUE}Test Case Details:${NC}"
        echo "$FINAL_RESULT" | jq -r '.results | keys[]' | while IFS= read -r test_name; do
            local VERDICT=$(echo "$FINAL_RESULT" | jq -r ".results[\"$test_name\"]")
            local FORMATTED_VERDICT=""
            case "$VERDICT" in
                "PASSED") FORMATTED_VERDICT="${GREEN}${VERDICT}${NC}" ;;
                "Time Limit Exceeded") FORMATTED_VERDICT="${YELLOW}${VERDICT}${NC}" ;;
                "Runtime Error") FORMATTED_VERDICT="${RED}${VERDICT} (e.g., SIGSEGV)${NC}" ;;
                "Wrong Answer") FORMATTED_VERDICT="${RED}${VERDICT}${NC}" ;;
                *) FORMATTED_VERDICT="${BLUE}${VERDICT}${NC}" ;;
            esac
            printf "  - %-20s %b\n" "$test_name:" "$FORMATTED_VERDICT"
        done

        echo -e "\n${BLUE}Summary for ${Q_NO}:${NC}"
        printf "  %-10s %b\n" "Passed:" "${GREEN}${PASSED_COUNT}${NC}"
        printf "  %-10s %b\n" "Failed:" "${RED}${FAILED_COUNT}${NC}"
        printf "  %-10s %b\n" "Marks:"  "${BLUE}${OBTAINED_MARKS} / ${QUESTION_FULL_MARKS}${NC}"

    elif [[ "$APP_STATUS" == *"Error"* ]]; then
        echo -e "${RED}An error occurred during evaluation: ${APP_STATUS}${NC}"
        echo "Details:"
        echo "$FINAL_RESULT" | jq '.'
    else
        echo -e "${YELLOW}Received an unknown status: ${APP_STATUS}${NC}"
        echo "Full Server Response:"
        echo "$STATUS_RESPONSE" | jq '.'
    fi
}


# --- Main Execution Logic ---
if [ "$#" -eq 0 ]; then
    echo -e "${BLUE}Processing all ${TOTAL_QUESTIONS} questions for Roll: ${ROLL_NO}${NC}"
    for (( i=1; i<=TOTAL_QUESTIONS; i++ )); do
        echo -e "\n${YELLOW}==================== Starting Question ${i} ====================${NC}"
        process_question "$i"
        echo -e "${YELLOW}==================== Finished Question ${i} ====================${NC}"
    done
    # echo -e "\n\n${BLUE}--- Grand Total ---${NC}"
    # printf "Marks:  ${GREEN}%d${NC} / ${BLUE}%d${NC}\n" "$total_obtained_marks" "$TOTAL_FULL_MARKS"

elif [ "$#" -eq 1 ]; then
    process_question "$1"
else
    echo -e "${YELLOW}Usage: $0 [question_number]${NC}"
    echo "Example: $0 2"
    echo "If no question number is provided, all questions will be submitted."
    exit 1
fi
