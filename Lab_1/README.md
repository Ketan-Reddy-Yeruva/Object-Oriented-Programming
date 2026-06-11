# Lab Environment Guidelines

## 1. Initial Setup

Complete these configuration steps before coding:

1. **Configure your environment:**
   
   - Open the `config.sh` file
   - Enter your **Roll Number in ALL CAPS** in the designated location

2. **Set up your workspace:**
   
   - Rename the folder **CX24B0XX** to your **Roll Number in ALL CAPS**
   - Navigate to your renamed folder
   - Begin implementing your solution in `Q1.cpp`

## 2. Testing Your Code

### Manual Testing (Individual Test Cases)

For compiling and running your code with custom input or individual test cases:

1. **Navigate to your directory:**
   
   - **GUI Method**: Right-click your roll number folder → "Open In Integrated Terminal" (VSCode) or "Open Terminal here"
   - **CLI Method**: Open terminal and run:
     
     ```
     cd YOUR_ROLL_NUMBER
     ```

2. **Compile your code:**
   
   ```
   g++ Q1.cpp
   ```
   
   This generates an executable file named `a.out`

3. **Run with test input:**
   
   ```
   ./a.out < path/to/input_file.txt
   ```

### Automated Sample Testing

To test against all provided sample cases:

1. Navigate to the **Improve root directory** (not your roll number folder)
2. Run the testing script for all questions:
   
   ```
   ./check.sh
   ```
3. Run the testing script for single question:
   
   ```
   ./check.sh 1
   ```
   
   1 is the question number

**Output files generated:**

- `Q1_log.txt` - Compilation and output logs
- `actual_output/` - Directory containing your program's output

### Private Test Cases

To evaluate against hidden test cases:

1. From the **Improve root directory**, run:
   
   ```
   ./submit.sh 1
   ```
   
   1 is the question number
2. Run the testing script for all questions:
   
   ```
   ./check.sh
   ```

**Important**: Create a backup of your `Q1.cpp` file before modifying, if your code passes some test cases.

## Best Practices

1. **Test incrementally**: Start with manual testing, then sample cases, finally private cases
2. **Backup frequently**: Save working versions of your code before major changes
3. **Verify setup**: Double-check that config.sh and folder names are correct
