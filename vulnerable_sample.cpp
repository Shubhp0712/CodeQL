/**
 * Sample C++ file with various security vulnerabilities and code issues
 * that can be detected by CodeQL
 */

#include <iostream>
#include <cstring>
#include <cstdlib>
#include <fstream>
#include <vector>
#include <memory>

using namespace std;

// Buffer Overflow vulnerability
void bufferOverflow(char* input) {
    char buffer[10];
    // Vulnerable: No bounds checking
    strcpy(buffer, input);
    cout << buffer << endl;
}

// Use After Free
void useAfterFree() {
    int* ptr = new int(42);
    delete ptr;
    // Vulnerable: Using freed memory
    cout << *ptr << endl;
}

// Memory Leak
void memoryLeak() {
    int* data = new int[100];
    // Vulnerable: Memory not freed
    if (data[0] == 0) {
        return; // Memory leak
    }
    delete[] data;
}

// NULL Pointer Dereference
void nullPointerDeref(int* ptr) {
    // Vulnerable: No null check
    cout << *ptr << endl;
}

// Integer Overflow
int integerOverflow(int a, int b) {
    // Vulnerable: No overflow check
    return a + b;
}

// SQL Injection (if using database library)
string buildQuery(string userId) {
    // Vulnerable: SQL injection
    return "SELECT * FROM users WHERE id = '" + userId + "'";
}

// Command Injection
void executeCommand(string userInput) {
    // Vulnerable: Command injection
    string cmd = "ls " + userInput;
    system(cmd.c_str());
}

// Hardcoded Credentials
const char* PASSWORD = "admin123";
const char* API_KEY = "sk-abcdef1234567890";
const char* SECRET = "MyHardcodedSecret";

// Unsafe gets() usage
void unsafeInput() {
    char buffer[50];
    // Vulnerable: gets() is unsafe
    gets(buffer);
    cout << buffer << endl;
}

// Format String vulnerability
void formatStringVuln(char* userInput) {
    // Vulnerable: Format string attack
    printf(userInput);
}

// Race Condition
int globalCounter = 0;

void incrementCounter() {
    // Vulnerable: Race condition
    int temp = globalCounter;
    temp++;
    globalCounter = temp;
}

// Array Index Out of Bounds
void arrayOutOfBounds() {
    int arr[5] = {1, 2, 3, 4, 5};
    // Vulnerable: Out of bounds access
    cout << arr[10] << endl;
}

// Double Free
void doubleFree() {
    int* ptr = new int(100);
    delete ptr;
    // Vulnerable: Double free
    delete ptr;
}

// Uninitialized Variable
void uninitializedVar() {
    int x;
    // Vulnerable: Using uninitialized variable
    if (x > 10) {
        cout << "Greater" << endl;
    }
}

// Resource Leak (File Handle)
void fileHandleLeak(const char* filename) {
    FILE* fp = fopen(filename, "r");
    if (fp) {
        char buffer[100];
        fgets(buffer, 100, fp);
        // Vulnerable: File not closed
        return;
    }
}

// Integer Division by Zero
int divideByZero(int a, int b) {
    // Vulnerable: No check for zero
    return a / b;
}

// Weak Cryptography
void weakCrypto(const char* data) {
    // Vulnerable: Using weak random
    srand(time(NULL));
    int key = rand();
    cout << "Encryption key: " << key << endl;
}

// Path Traversal
void readFile(string filename) {
    // Vulnerable: Path traversal
    string path = "/var/data/" + filename;
    ifstream file(path);
    string content;
    getline(file, content);
    cout << content << endl;
}

// Type Confusion
void typeConfusion() {
    int* intPtr = new int(42);
    // Vulnerable: Type confusion
    char* charPtr = (char*)intPtr;
    cout << charPtr[0] << endl;
}

// Missing Return Statement
int missingReturn(int x) {
    if (x > 0) {
        return 1;
    }
    // Vulnerable: No return for negative/zero case
}

// Unreachable Code
void unreachableCode(int x) {
    if (x > 0) {
        return;
    } else {
        return;
    }
    cout << "This will never execute" << endl; // Dead code
}

// Sign Extension Error
void signExtension() {
    short s = -1;
    // Vulnerable: Sign extension issue
    unsigned int u = s;
    cout << u << endl;
}

// Stack Overflow (recursion)
void infiniteRecursion(int x) {
    // Vulnerable: No base case
    infiniteRecursion(x + 1);
}

// Insecure strncpy usage
void insecureStrncpy(char* dest, const char* src) {
    // Vulnerable: May not null-terminate
    strncpy(dest, src, 10);
    cout << dest << endl;
}

// Time-of-Check Time-of-Use (TOCTOU)
void toctouVuln(const char* filename) {
    // Vulnerable: TOCTOU race condition
    if (access(filename, F_OK) == 0) {
        FILE* fp = fopen(filename, "r");
        // File might be modified between check and use
    }
}

// Pointer Arithmetic Error
void pointerArithmetic() {
    int arr[5] = {1, 2, 3, 4, 5};
    int* ptr = arr;
    // Vulnerable: Unsafe pointer arithmetic
    ptr += 10;
    cout << *ptr << endl;
}

// Missing Bounds Check in Vector
void vectorBoundsError(vector<int>& vec, int index) {
    // Vulnerable: No bounds check
    cout << vec[index] << endl;
}

// Unchecked Return Value
void uncheckedReturn() {
    FILE* fp = fopen("data.txt", "r");
    // Vulnerable: Not checking if fopen succeeded
    char buffer[100];
    fgets(buffer, 100, fp);
    fclose(fp);
}

// Memory Allocation Without Check
void uncheckedMalloc() {
    int* data = (int*)malloc(1000000000000);
    // Vulnerable: Not checking if malloc succeeded
    data[0] = 42;
    free(data);
}

// Sensitive Data in Log
void logSensitiveData(const char* username, const char* password) {
    // Vulnerable: Logging sensitive information
    cout << "Login attempt - User: " << username << " Password: " << password << endl;
}

// Improper Exception Handling
void improperException() {
    try {
        int* ptr = new int[1000000000000];
    } catch (...) {
        // Vulnerable: Catching all exceptions without handling
    }
}

// Global Variable Modification
int globalState = 0;

void modifyGlobalState(int value) {
    // Vulnerable: Uncontrolled global state modification
    globalState = value;
}

int main() {
    // Various vulnerable function calls
    char longInput[100];
    strcpy(longInput, "This is a very long string that will overflow");
    bufferOverflow(longInput);
    
    useAfterFree();
    memoryLeak();
    
    int* nullPtr = nullptr;
    nullPointerDeref(nullPtr);
    
    executeCommand("some_user_input");
    
    cout << "Password: " << PASSWORD << endl;
    
    divideByZero(10, 0);
    
    return 0;
}
