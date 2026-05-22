#include <iostream>
#include <cstring>
#include <cctype> // For isalpha and isspace
#include <limits> // For numeric limits
#include <iomanip> // For setw, setfill, and left
#include <cstdio> // For file handling

using namespace std;

// Custom data structures
struct Employee {
    int id;
    char name[50];
    char position[50];
};

struct Attendance {
    int id;
    char date[20];
    char status[10]; // Present/Absent
};

struct Payroll {
    int id;
    float salary;
    char month[20];
};

struct Performance {
    int id;
    char rating[10]; // Excellent/Good/Average/Poor
};

// Node structure for linked list
template <typename T>
struct Node {
    T data;
    Node* next;
};

// Linked list class
template <typename T>
class LinkedList {
private:
    Node<T>* head;

public:
    LinkedList() : head(nullptr) {}

    ~LinkedList() {
        Node<T>* current = head;
        while (current != nullptr) {
            Node<T>* next = current->next;
            delete current;
            current = next;
        }
    }

    void add(const T& data) {
        Node<T>* newNode = new Node<T>{data, nullptr};
        if (head == nullptr) {
            head = newNode;
        } else {
            Node<T>* current = head;
            while (current->next != nullptr) {
                current = current->next;
            }
            current->next = newNode;
        }
    }

    Node<T>* getHead() const {
        return head;
    }

    T* searchById(int id) const {
        Node<T>* current = head;
        while (current != nullptr) {
            if (current->data.id == id) {
                return &(current->data);
            }
            current = current->next;
        }
        return nullptr;
    }

    bool removeById(int id) {
        Node<T>* current = head;
        Node<T>* prev = nullptr;

        while (current != nullptr) {
            if (current->data.id == id) {
                if (prev == nullptr) {
                    head = current->next; // Remove the head node
                } else {
                    prev->next = current->next; // Remove a middle or tail node
                }
                delete current;
                return true; // Record deleted successfully
            }
            prev = current;
            current = current->next;
        }
        return false; // Record not found
    }

    bool isIdUnique(int id) const {
        Node<T>* current = head;
        while (current != nullptr) {
            if (current->data.id == id) {
                return false; // ID already exists
            }
            current = current->next;
        }
        return true; // ID is unique
    }
};

// Stack Node structure
struct StackNode {
    string operation; // Stores the operation type (e.g., "Add", "Delete", "Modify")
    int id;           // ID of the record involved in the operation
    union {
        Employee employee;
        Attendance attendance;
        Payroll payroll;
        Performance performance;
    } data;           // Stores the record data
    StackNode* next;
};

// Stack class
class Stack {
private:
    StackNode* top;

public:
    Stack() : top(nullptr) {}

    ~Stack() {
        while (!isEmpty()) {
            pop();
        }
    }

    // Check if the stack is empty
    bool isEmpty() const {
        return top == nullptr;
    }

    // Push an operation onto the stack
    void push(const string& operation, int id, const void* record, const string& recordType) {
        StackNode* newNode = new StackNode;
        newNode->operation = operation;
        newNode->id = id;
        newNode->next = top;

        // Store the record data based on its type
        if (recordType == "Employee") {
            newNode->data.employee = *static_cast<const Employee*>(record);
        } else if (recordType == "Attendance") {
            newNode->data.attendance = *static_cast<const Attendance*>(record);
        } else if (recordType == "Payroll") {
            newNode->data.payroll = *static_cast<const Payroll*>(record);
        } else if (recordType == "Performance") {
            newNode->data.performance = *static_cast<const Performance*>(record);
        }

        top = newNode;
    }

    // Pop the top operation from the stack
    void pop() {
        if (isEmpty()) {
            cout << "Stack is empty. Cannot pop.\n";
            return;
        }
        StackNode* temp = top;
        top = top->next;
        delete temp;
    }

    // Get the top operation
    string peek() const {
        if (isEmpty()) {
            return "Stack is empty.";
        }
        return top->operation;
    }

    // Undo the most recent operation
    void undo(LinkedList<Employee>& employees, LinkedList<Attendance>& attendance,
              LinkedList<Payroll>& payroll, LinkedList<Performance>& performance) {
        if (isEmpty()) {
            cout << "No operations to undo.\n";
            return;
        }

        StackNode* topNode = top;
        string operation = topNode->operation;
        int id = topNode->id;

        if (operation.find("Added") != string::npos) {
            // Undo an add operation by deleting the record
            if (operation.find("Employee") != string::npos) {
                employees.removeById(id);
            } else if (operation.find("Attendance") != string::npos) {
                attendance.removeById(id);
            } else if (operation.find("Payroll") != string::npos) {
                payroll.removeById(id);
            } else if (operation.find("Performance") != string::npos) {
                performance.removeById(id);
            }
            cout << "Undo: Removed " << operation.substr(6) << ".\n";
        } else if (operation.find("Deleted") != string::npos) {
            // Undo a delete operation by adding the record back
            if (operation.find("Employee") != string::npos) {
                employees.add(topNode->data.employee);
            } else if (operation.find("Attendance") != string::npos) {
                attendance.add(topNode->data.attendance);
            } else if (operation.find("Payroll") != string::npos) {
                payroll.add(topNode->data.payroll);
            } else if (operation.find("Performance") != string::npos) {
                performance.add(topNode->data.performance);
            }
            cout << "Undo: Restored " << operation.substr(8) << ".\n";
        } else if (operation.find("Modified") != string::npos) {
            // Undo a modify operation by reverting to the old record
            if (operation.find("Employee") != string::npos) {
                Employee* record = employees.searchById(id);
                if (record) {
                    *record = topNode->data.employee;
                }
            } else if (operation.find("Attendance") != string::npos) {
                Attendance* record = attendance.searchById(id);
                if (record) {
                    *record = topNode->data.attendance;
                }
            } else if (operation.find("Payroll") != string::npos) {
                Payroll* record = payroll.searchById(id);
                if (record) {
                    *record = topNode->data.payroll;
                }
            } else if (operation.find("Performance") != string::npos) {
                Performance* record = performance.searchById(id);
                if (record) {
                    *record = topNode->data.performance;
                }
            }
            cout << "Undo: Reverted " << operation.substr(9) << ".\n";
        }

        pop(); // Remove the operation from the stack
    }

    // Display all operations in the stack (for debugging or logging)
    void display() const {
        StackNode* current = top;
        while (current != nullptr) {
            cout << current->operation << " (ID: " << current->id << ")\n";
            current = current->next;
        }
    }
};

// Global linked lists to store data
LinkedList<Employee> employees;
LinkedList<Attendance> attendance;
LinkedList<Payroll> payroll;
LinkedList<Performance> performance;

// Global stack to track operations
Stack operationStack;

// Function prototypes
void adminMode();
void viewEmployeeRecords();
void viewAttendanceRecords();
void viewPayrollRecords();
void viewPerformanceRecords();
template <typename T>
void addRecord(const char* recordType, LinkedList<T>& list, void (*inputRecord)(void*));
void inputEmployeeRecord(void* record);
void inputAttendanceRecord(void* record);
void inputPayrollRecord(void* record);
void inputPerformanceRecord(void* record);
template <typename T>
void modifyRecord(const char* recordType, LinkedList<T>& list, void (*inputRecord)(void*), int id);
template <typename T>
void deleteRecord(const char* recordType, LinkedList<T>& list);
void sortAllRecords();
void searchEmployeeById();
void saveDataToFiles();

// Function to initialize the database with 10 employees
void initializeDatabase() {
    Employee empData[10] = {
        {3, "Huang Hen Yang", "Manager"},
        {1, "Chong Jie Neng", "Designer"},
        {2, "Zou Jie Je", "Penetration Tester"},
        {5, "Kathy Wong", "Web Developer"},
        {4, "Mohammad Aiman", "HR"},
        {6, "Samsul Shamil", "HR"},
        {7, "Faiz Aiman", "Accountant"},
        {8, "Jason Tang", "Marketing"},
        {9, "Murugan", "Software Engineer"},
        {10, "Chong Xin Yi", "Accountant"}
    };

    for (int i = 0; i < 10; i++) {
        employees.add(empData[i]);
    }

    // Add attendance records
    Attendance attData[10] = {
        {1, "01/10/2023", "P"},
        {2, "01/10/2023", "P"},
        {3, "01/10/2023", "P"},
        {4, "01/10/2023", "P"},
        {5, "01/10/2023", "P"},
        {6, "01/10/2023", "A"},
        {7, "01/10/2023", "P"},
        {8, "01/10/2023", "P"},
        {9, "01/10/2023", "P"},
        {10, "01/10/2023", "A"}
    };

    for (int i = 0; i < 10; i++) {
        attendance.add(attData[i]);
    }

    // Add payroll records
    Payroll payData[10] = {
        {1, 5000.0, "10/2024"},
        {2, 7500.0, "10/2024"},
        {3, 12000.0, "10/2024"},
        {4, 3500.0, "10/2024"},
        {5, 5500.0, "10/2024"},
        {6, 3500.0, "10/2024"},
        {7, 4000.0, "10/2024"},
        {8, 4500.0, "10/2024"},
        {9, 8800.0, "10/2024"},
        {10, 4600.0, "10/2024"}
    };

    for (int i = 0; i < 10; i++) {
        payroll.add(payData[i]);
    }

    // Add performance records
    Performance perfData[10] = {
        {1, "Excellent"},
        {2, "Good"},
        {3, "Average"},
        {4, "Good"},
        {5, "Average"},
        {6, "Excellent"},
        {7, "Good"},
        {8, "Excellent"},
        {9, "Average"},
        {10, "Poor"}
    };

    for (int i = 0; i < 10; i++) {
        performance.add(perfData[i]);
    }
}

// Function to validate integer input
int getIntegerInput(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) { // Check if input is invalid
            cin.clear(); // Clear the error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard invalid input
            cout << "Invalid input. Please enter an integer.\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard any extra input
            return value;
        }
    }
}

// Function to validate float input
float getFloatInput(const string& prompt) {
    float value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) { // Check if input is invalid
            cin.clear(); // Clear the error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard invalid input
            cout << "Invalid input. Please enter a number.\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard any extra input
            return value;
        }
    }
}

// Function to validate alphabetic input (letters and spaces)
bool isAlphabetic(const string& input) {
    for (char ch : input) {
        if (!isalpha(ch) && !isspace(ch)) {
            return false; // Non-alphabetic character found
        }
    }
    return true; // All characters are alphabetic or spaces
}

// Function to get alphabetic input
void getAlphabeticInput(const string& prompt, char* output, int maxLength) {
    while (true) {
        cout << prompt;
        cin.getline(output, maxLength);

        // Check if the input contains only characters
        if (isAlphabetic(output) && strlen(output) > 0) {
            break; // Valid input
        } else {
            cout << "Invalid input. Please enter only characters and ensure the field is not empty.\n";
        }
    }
}

// Function to validate date input (DD/MM/YYYY)
bool isValidDate(const string& date) {
    if (date.length() != 10 || date[2] != '/' || date[5] != '/') {
        return false; // Invalid format
    }

    int day = stoi(date.substr(0, 2));
    int month = stoi(date.substr(3, 2));
    int year = stoi(date.substr(6, 4));

    if (day < 1 || day > 31 || month < 1 || month > 12 || year < 1900 || year > 2100) {
        return false; // Invalid day, month, or year
    }

    return true; // Valid date
}

// Function to validate status input (only 'P' or 'A')
bool isValidStatus(const string& status) {
    return (status == "P" || status == "A");
}

// Function to validate month input (MM/YYYY)
bool isValidMonth(const string& month) {
    if (month.length() != 7 || month[2] != '/') {
        return false; // Invalid format
    }

    int mm = stoi(month.substr(0, 2));
    int yyyy = stoi(month.substr(3, 4));

    if (mm < 1 || mm > 12 || yyyy < 1900 || yyyy > 2100) {
        return false; // Invalid month or year
    }

    return true; // Valid month
}

// Function to validate performance rating input (only specific values)
bool isValidRating(const string& rating) {
    return (rating == "Excellent" || rating == "Good" || rating == "Average" || rating == "Poor");
}

// Function to search for an employee by ID and display all their records
void searchEmployeeById() {
    int id = getIntegerInput("Enter Employee ID to search: ");

    // Search for employee record
    Employee* emp = employees.searchById(id);
    if (emp != nullptr) {
        cout << "\nEmployee Record:\n";
        cout << "ID: " << emp->id << ", Name: " << emp->name << ", Position: " << emp->position << "\n";
    } else {
        cout << "Employee record with ID " << id << " not found.\n";
        return; // Exit if employee record is not found
    }

    // Search for attendance record
    Attendance* att = attendance.searchById(id);
    if (att != nullptr) {
        cout << "\nAttendance Record:\n";
        cout << "ID: " << att->id << ", Date: " << att->date << ", Status: " << att->status << "\n";
    } else {
        cout << "Attendance record for ID " << id << " not found.\n";
    }

    // Search for payroll record
    Payroll* pay = payroll.searchById(id);
    if (pay != nullptr) {
        cout << "\nPayroll Record:\n";
        cout << "ID: " << pay->id << ", Month: " << pay->month << ", Salary: " << pay->salary << "\n";
    } else {
        cout << "Payroll record for ID " << id << " not found.\n";
    }

    // Search for performance record
    Performance* perf = performance.searchById(id);
    if (perf != nullptr) {
        cout << "\nPerformance Record:\n";
        cout << "ID: " << perf->id << ", Rating: " << perf->rating << "\n";
    } else {
        cout << "Performance record for ID " << id << " not found.\n";
    }
}

// Function to check the password for Administration Mode
bool checkAdminPassword() {
    string password;
    cout << "Enter Administration Password: ";
    cin >> password;
    return password == "admin"; // Password is "admin"
}

// Function to display a horizontal line for the table
void printHorizontalLine(int width) {
    cout << setw(width) << setfill('-') << "" << setfill(' ') << "\n";
}

// View Employee Records (in a table format with left-aligned data)
void viewEmployeeRecords() {
    cout << "\nEmployee Records:\n";
    printHorizontalLine(65);
    cout << "| " << left << setw(5) << "ID" << " | " << setw(25) << "Name" << " | " << setw(25) << "Position" << " |\n";
    printHorizontalLine(65);

    Node<Employee>* current = employees.getHead();
    while (current != nullptr) {
        cout << "| " << left << setw(5) << current->data.id << " | " << setw(25) << current->data.name << " | " << setw(25) << current->data.position << " |\n";
        current = current->next;
    }
    printHorizontalLine(65);
}

// View Attendance Records (in a table format with left-aligned data)
void viewAttendanceRecords() {
    cout << "\nAttendance Records:\n";
    cout << "\nPresent (P) , Absent (A)\n";
    printHorizontalLine(68);
    cout << "| " << left << setw(5) << "ID" << " | " << setw(25) << "Name" << " | " << setw(15) << "Date" << " | " << setw(10) << "Status" << " |\n";
    printHorizontalLine(68);

    Node<Attendance>* current = attendance.getHead();
    while (current != nullptr) {
        Employee* emp = employees.searchById(current->data.id); // Fetch employee name
        string name = (emp != nullptr) ? emp->name : "[Unknown]";
        cout << "| " << left << setw(5) << current->data.id << " | " << setw(25) << name << " | " << setw(15) << current->data.date << " | " << setw(10) << current->data.status << " |\n";
        current = current->next;
    }
    printHorizontalLine(68);
}

// View Payroll Records (in a table format with left-aligned data)
void viewPayrollRecords() {
    cout << "\nPayroll Records:\n";
    printHorizontalLine(73);
    cout << "| " << left << setw(5) << "ID" << " | " << setw(25) << "Name" << " | " << setw(15) << "Month" << " | " << setw(15) << "Salary (RM)" << " |\n";
    printHorizontalLine(73);

    Node<Payroll>* current = payroll.getHead();
    while (current != nullptr) {
        Employee* emp = employees.searchById(current->data.id); // Fetch employee name
        string name = (emp != nullptr) ? emp->name : "[Unknown]";
        cout << "| " << left << setw(5) << current->data.id << " | " << setw(25) << name << " | " << setw(15) << current->data.month << " | " << setw(15) << fixed << setprecision(2) << current->data.salary << " |\n";
        current = current->next;
    }
    printHorizontalLine(73);
}

// View Performance Records (in a table format with left-aligned data)
void viewPerformanceRecords() {
    cout << "\nPerformance Records:\n";
    printHorizontalLine(60);
    cout << "| " << left << setw(5) << "ID" << " | " << setw(25) << "Name" << " | " << setw(20) << "Rating" << " |\n";
    printHorizontalLine(60);

    Node<Performance>* current = performance.getHead();
    while (current != nullptr) {
        Employee* emp = employees.searchById(current->data.id); // Fetch employee name
        string name = (emp != nullptr) ? emp->name : "[Unknown]";
        cout << "| " << left << setw(5) << current->data.id << " | " << setw(25) << name << " | " << setw(20) << current->data.rating << " |\n";
        current = current->next;
    }
    printHorizontalLine(60);
}

// Admin Mode Functions
void adminMode() {
    while (true) {
        cout << "\nAdministration Mode:\n"
             << "1. Add Employee\n"
             << "2. Add Attendance\n"
             << "3. Add Payroll\n"
             << "4. Add Performance\n"
             << "5. Modify Employee\n"
             << "6. Modify Attendance\n"
             << "7. Modify Payroll\n"
             << "8. Modify Performance\n"
             << "9. Delete Employee\n"
             << "10. Delete Attendance\n"
             << "11. Delete Payroll\n"
             << "12. Delete Performance\n"
             << "13. Sort All Records by Employee ID\n"
             << "14. View Recent Operations\n"
             << "15. Undo Last Operation\n"
             << "16. Exit to Main Menu\n";

        int choice = getIntegerInput("Enter your choice: ");

        switch (choice) {
            case 1:
                addRecord("Employee", employees, inputEmployeeRecord);
                break;
            case 2:
                addRecord("Attendance", attendance, inputAttendanceRecord);
                break;
            case 3:
                addRecord("Payroll", payroll, inputPayrollRecord);
                break;
            case 4:
                addRecord("Performance", performance, inputPerformanceRecord);
                break;
            case 5:
                modifyRecord("Employee", employees, inputEmployeeRecord, 0);
                break;
            case 6:
                modifyRecord("Attendance", attendance, inputAttendanceRecord, 0);
                break;
            case 7:
                modifyRecord("Payroll", payroll, inputPayrollRecord, 0);
                break;
            case 8:
                modifyRecord("Performance", performance, inputPerformanceRecord, 0);
                break;
            case 9:
                deleteRecord("Employee", employees);
                break;
            case 10:
                deleteRecord("Attendance", attendance);
                break;
            case 11:
                deleteRecord("Payroll", payroll);
                break;
            case 12:
                deleteRecord("Performance", performance);
                break;
            case 13:
                sortAllRecords();
                break;
            case 14:
                operationStack.display();
                break;
            case 15:
                operationStack.undo(employees, attendance, payroll, performance);
                break;
            case 16:
                cout << "Exiting Administration Mode.\n";
                return;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    }
}

// Generic function to add records
template <typename T>
void addRecord(const char* recordType, LinkedList<T>& list, void (*inputRecord)(void*)) {
    T newRecord;
    inputRecord(&newRecord);

    // Check if the Employee ID exists (only for Attendance, Payroll, and Performance records)
    if (strcmp(recordType, "Employee") != 0 && employees.searchById(newRecord.id) == nullptr) {
        cout << "Error: Employee ID " << newRecord.id << " does not exist. Record not added.\n";
        return;
    }

    // Check if the record already exists (only for Attendance, Payroll, and Performance records)
    if (strcmp(recordType, "Employee") != 0 && list.searchById(newRecord.id) != nullptr) {
        cout << "Error: " << recordType << " record for Employee ID " << newRecord.id << " already exists. Record not added.\n";
        return;
    }

    // Check if the ID is unique (only for Employee records)
    if (strcmp(recordType, "Employee") == 0 && !employees.isIdUnique(newRecord.id)) {
        cout << "Error: Employee ID " << newRecord.id << " already exists. Record not added.\n";
        return;
    }

    list.add(newRecord);
    cout << recordType << " record added successfully.\n";

    // Push the operation onto the stack
    operationStack.push("Added " + string(recordType), newRecord.id, &newRecord, recordType);
}

// Functions to input specific records
void inputEmployeeRecord(void* record) {
    Employee* emp = static_cast<Employee*>(record);
    while (true) {
        cout << "Enter Employee ID: ";
        cin >> emp->id;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter an integer.\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
    }
    getAlphabeticInput("Enter Employee Name: ", emp->name, 50);
    getAlphabeticInput("Enter Employee Position: ", emp->position, 50);
}

void inputAttendanceRecord(void* record) {
    Attendance* att = static_cast<Attendance*>(record);
    while (true) {
        cout << "Enter Employee ID: ";
        cin >> att->id;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter an integer.\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
    }
    while (true) {
        cout << "Enter Date (DD/MM/YYYY): ";
        cin.getline(att->date, 20);
        if (isValidDate(att->date)) {
            break;
        } else {
            cout << "Invalid date. Please enter a valid date in the format DD/MM/YYYY (numbers and slashes only).\n";
        }
    }
    while (true) {
        cout << "Enter Status (Present(P) /Absent(A) ): ";
        cin.getline(att->status, 10);
        if (isValidStatus(att->status)) {
            break;
        } else {
            cout << "Invalid status. Please enter 'P' for Present or 'A' for Absent.\n";
        }
    }
}

void inputPayrollRecord(void* record) {
    Payroll* pay = static_cast<Payroll*>(record);
    while (true) {
        cout << "Enter Employee ID: ";
        cin >> pay->id;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter an integer.\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
    }
    pay->salary = getFloatInput("Enter Salary: ");
    while (true) {
        cout << "Enter Month (MM/YYYY): ";
        cin.getline(pay->month, 20);
        if (isValidMonth(pay->month)) {
            break;
        } else {
            cout << "Invalid month. Please enter a valid month in the format MM/YYYY (numbers and slashes only).\n";
        }
    }
}

void inputPerformanceRecord(void* record) {
    Performance* perf = static_cast<Performance*>(record);
    while (true) {
        cout << "Enter Employee ID: ";
        cin >> perf->id;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter an integer.\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
    }
    while (true) {
        cout << "Enter Rating (Excellent/Good/Average/Poor): ";
        cin.getline(perf->rating, 10);
        if (isValidRating(perf->rating)) {
            break;
        } else {
            cout << "Invalid rating. Please enter one of the following: Excellent, Good, Average, Poor.\n";
        }
    }
}

// Generic function to modify records
template <typename T>
void modifyRecord(const char* recordType, LinkedList<T>& list, void (*inputRecord)(void*), int id) {
    if (id == 0) {
        id = getIntegerInput("Enter Employee ID to modify: ");
    }

    T* record = list.searchById(id);
    if (record != nullptr) {
        T oldRecord = *record; // Save the old record for undo
        inputRecord(record);
        cout << recordType << " record updated.\n";

        // Push the operation onto the stack
        operationStack.push("Modified " + string(recordType), id, &oldRecord, recordType);
    } else {
        cout << recordType << " record not found.\n";
    }
}

// Generic function to delete records
template <typename T>
void deleteRecord(const char* recordType, LinkedList<T>& list) {
    int id = getIntegerInput("Enter ID to delete: ");
    T* record = list.searchById(id);
    if (record != nullptr) {
        T deletedRecord = *record; // Save the deleted record for undo
        if (list.removeById(id)) {
            cout << recordType << " record with ID " << id << " deleted successfully.\n";

            // Push the operation onto the stack
            operationStack.push("Deleted " + string(recordType), id, &deletedRecord, recordType);
        }
    } else {
        cout << recordType << " record with ID " << id << " not found.\n";
    }
}

// Function to swap two nodes in a linked list
template <typename T>
void swapNodes(Node<T>* a, Node<T>* b) {
    T temp = a->data;
    a->data = b->data;
    b->data = temp;
}

// Function to sort a linked list by Employee ID using Bubble Sort
template <typename T>
void bubbleSortById(LinkedList<T>& list) {
    Node<T>* current = list.getHead();
    Node<T>* index = nullptr;

    if (current == nullptr) {
        return; // List is empty
    }

    // Bubble Sort implementation
    while (current != nullptr) {
        index = current->next;
        while (index != nullptr) {
            if (current->data.id > index->data.id) {
                // Swap the data of the two nodes
                swapNodes(current, index);
            }
            index = index->next;
        }
        current = current->next;
    }
}

// Function to sort all records by Employee ID
void sortAllRecords() {
    bubbleSortById(employees);
    bubbleSortById(attendance);
    bubbleSortById(payroll);
    bubbleSortById(performance);
    cout << "All records sorted by Employee ID in ascending order.\n";
}

// Function to save all data to files
void saveDataToFiles() {
    // Save Employee records to employees.txt
    FILE* empFile = fopen("employees.txt", "w");
    if (empFile) {
        Node<Employee>* empCurrent = employees.getHead();
        while (empCurrent != nullptr) {
            fprintf(empFile, "%d,%s,%s\n", empCurrent->data.id, empCurrent->data.name, empCurrent->data.position);
            empCurrent = empCurrent->next;
        }
        fclose(empFile);
        cout << "Employee data saved to employees.txt successfully.\n";
    } else {
        cerr << "Error: Unable to open employees.txt for saving.\n";
    }

    // Save Attendance records to attendance.txt
    FILE* attFile = fopen("attendance.txt", "w");
    if (attFile) {
        Node<Attendance>* attCurrent = attendance.getHead();
        while (attCurrent != nullptr) {
            Employee* emp = employees.searchById(attCurrent->data.id); // Fetch employee name
            string name = (emp != nullptr) ? emp->name : "[Unknown]";
            fprintf(attFile, "%d,%s,%s,%s\n", attCurrent->data.id, name.c_str(), attCurrent->data.date, attCurrent->data.status);
            attCurrent = attCurrent->next;
        }
        fclose(attFile);
        cout << "Attendance data saved to attendance.txt successfully.\n";
    } else {
        cerr << "Error: Unable to open attendance.txt for saving.\n";
    }

    // Save Payroll records to payroll.txt
    FILE* payFile = fopen("payroll.txt", "w");
    if (payFile) {
        Node<Payroll>* payCurrent = payroll.getHead();
        while (payCurrent != nullptr) {
            Employee* emp = employees.searchById(payCurrent->data.id); // Fetch employee name
            string name = (emp != nullptr) ? emp->name : "[Unknown]";
            fprintf(payFile, "%d,%s,%.2f,%s\n", payCurrent->data.id, name.c_str(), payCurrent->data.salary, payCurrent->data.month);
            payCurrent = payCurrent->next;
        }
        fclose(payFile);
        cout << "Payroll data saved to payroll.txt successfully.\n";
    } else {
        cerr << "Error: Unable to open payroll.txt for saving.\n";
    }

    // Save Performance records to performance.txt
    FILE* perfFile = fopen("performance.txt", "w");
    if (perfFile) {
        Node<Performance>* perfCurrent = performance.getHead();
        while (perfCurrent != nullptr) {
            Employee* emp = employees.searchById(perfCurrent->data.id); // Fetch employee name
            string name = (emp != nullptr) ? emp->name : "[Unknown]";
            fprintf(perfFile, "%d,%s,%s\n", perfCurrent->data.id, name.c_str(), perfCurrent->data.rating);
            perfCurrent = perfCurrent->next;
        }
        fclose(perfFile);
        cout << "Performance data saved to performance.txt successfully.\n";
    } else {
        cerr << "Error: Unable to open performance.txt for saving.\n";
    }
}

int main() {
    cout << "*******************************************************\n";
    cout << "*                                                     *\n";
    cout << "*       Welcome to the HR Management System!          *\n";
    cout << "*                                                     *\n";
    cout << "*   This system allows you to manage employee         *\n";
    cout << "*   records, attendance, payroll, and performance.    *\n";
    cout << "*                                                     *\n";
    cout << "*  Please select an option from the main page below.  *\n";
    cout << "*                                                     *\n";
    cout << "*******************************************************\n\n";

    // Initialize the database with 10 employees
    initializeDatabase();

    while (true) {
        cout << "\nMain page:\n\n"
             << "1. View Employee Records\n"
             << "2. View Attendance Records\n"
             << "3. View Payroll Records\n"
             << "4. View Performance Records\n"
             << "5. Administration Mode\n"
             << "6. Search Employee by ID\n"
             << "7. Save Data to Files\n"
             << "8. Exit\n";

        int choice = getIntegerInput("\nEnter your choice: ");

        switch (choice) {
            case 1:
                viewEmployeeRecords();
                break;
            case 2:
                viewAttendanceRecords();
                break;
            case 3:
                viewPayrollRecords();
                break;
            case 4:
                viewPerformanceRecords();
                break;
            case 5:
                if (checkAdminPassword()) {
                    adminMode();
                } else {
                    cout << "Incorrect password. Please try again!.\n";
                }

                break;
            case 6:
                searchEmployeeById();
                break;
            case 7:
                saveDataToFiles();
                break;
            case 8:
                cout << "****************************************************\n";
                cout << "*                                                  *\n";
                cout << "*       Saving data and exiting the system.        *\n";
                cout << "*   Thank you for using HR Management System!      *\n";
                cout << "*                                                  *\n";
                cout << "****************************************************\n\n";
                saveDataToFiles();
                return 0;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    }

    return 0;
}
