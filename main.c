#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EMPLOYEES 100
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100
#define MAX_PHONE_LENGTH 15
#define MAX_DEPARTMENT_LENGTH 30
#define FILENAME "employees.dat"

// Employee structure
typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char department[MAX_DEPARTMENT_LENGTH];
    float salary;
    int age;
} Employee;

// Global variables
Employee employees[MAX_EMPLOYEES];
int employee_count = 0;
int next_id = 1;

// Function prototypes
void display_menu();
void add_employee();
void view_all_employees();
void search_employee();
void update_employee();
void delete_employee();
void display_statistics();
void save_to_file();
void load_from_file();
void clear_screen();
void wait_for_enter();
int get_valid_int(const char* prompt, int min, int max);
float get_valid_float(const char* prompt, float min, float max);
void get_valid_string(const char* prompt, char* dest, int max_length);
int is_valid_email(const char* email);
int is_valid_phone(const char* phone);

// Main function
int main() {
    load_from_file();
    
    int choice;
    
    while (1) {
        clear_screen();
        display_menu();
        
        choice = get_valid_int("Enter your choice (1-8): ", 1, 8);
        
        switch (choice) {
            case 1:
                add_employee();
                break;
            case 2:
                view_all_employees();
                break;
            case 3:
                search_employee();
                break;
            case 4:
                update_employee();
                break;
            case 5:
                delete_employee();
                break;
            case 6:
                display_statistics();
                break;
            case 7:
                save_to_file();
                printf("\nData saved successfully!\n");
                wait_for_enter();
                break;
            case 8:
                save_to_file();
                printf("\nThank you for using Employee Management System!\n");
                exit(0);
            default:
                printf("\nInvalid choice! Please try again.\n");
                wait_for_enter();
        }
    }
    
    return 0;
}

// Display main menu
void display_menu() {
    printf("╔══════════════════════════════════════════════════════════════╗\n");
    printf("║                    EMPLOYEE MANAGEMENT SYSTEM                ║\n");
    printf("╠══════════════════════════════════════════════════════════════╣\n");
    printf("║  1. Add Employee                                             ║\n");
    printf("║  2. View All Employees                                       ║\n");
    printf("║  3. Search Employee                                          ║\n");
    printf("║  4. Update Employee                                          ║\n");
    printf("║  5. Delete Employee                                          ║\n");
    printf("║  6. Display Statistics                                       ║\n");
    printf("║  7. Save Data                                                ║\n");
    printf("║  8. Exit                                                     ║\n");
    printf("╚══════════════════════════════════════════════════════════════╝\n");
    printf("\nCurrent employees: %d/%d\n", employee_count, MAX_EMPLOYEES);
}

// Add a new employee
void add_employee() {
    if (employee_count >= MAX_EMPLOYEES) {
        printf("\n❌ Error: Maximum number of employees reached!\n");
        wait_for_enter();
        return;
    }
    
    clear_screen();
    printf("╔══════════════════════════════════════════════════════════════╗\n");
    printf("║                        ADD EMPLOYEE                          ║\n");
    printf("╚══════════════════════════════════════════════════════════════╝\n\n");
    
    Employee new_emp;
    new_emp.id = next_id++;
    
    get_valid_string("Enter employee name: ", new_emp.name, MAX_NAME_LENGTH);
    
    do {
        get_valid_string("Enter email address: ", new_emp.email, MAX_EMAIL_LENGTH);
        if (!is_valid_email(new_emp.email)) {
            printf("❌ Invalid email format! Please use format: user@domain.com\n");
        }
    } while (!is_valid_email(new_emp.email));
    
    do {
        get_valid_string("Enter phone number: ", new_emp.phone, MAX_PHONE_LENGTH);
        if (!is_valid_phone(new_emp.phone)) {
            printf("❌ Invalid phone format! Please use format: +1234567890\n");
        }
    } while (!is_valid_phone(new_emp.phone));
    
    get_valid_string("Enter department: ", new_emp.department, MAX_DEPARTMENT_LENGTH);
    new_emp.salary = get_valid_float("Enter salary: ", 0.0, 1000000.0);
    new_emp.age = get_valid_int("Enter age: ", 18, 100);
    
    employees[employee_count++] = new_emp;
    
    printf("\n✅ Employee added successfully!\n");
    printf("Employee ID: %d\n", new_emp.id);
    wait_for_enter();
}

// View all employees
void view_all_employees() {
    clear_screen();
    printf("╔══════════════════════════════════════════════════════════════╗\n");
    printf("║                     ALL EMPLOYEES                            ║\n");
    printf("╚══════════════════════════════════════════════════════════════╝\n\n");
    
    if (employee_count == 0) {
        printf("No employees found.\n");
        wait_for_enter();
        return;
    }
    
    printf("%-5s %-20s %-25s %-15s %-15s %-10s %-5s\n", 
           "ID", "Name", "Email", "Phone", "Department", "Salary", "Age");
    printf("═══════════════════════════════════════════════════════════════════════════════════════════════════════\n");
    
    for (int i = 0; i < employee_count; i++) {
        printf("%-5d %-20s %-25s %-15s %-15s $%-9.2f %-5d\n",
               employees[i].id,
               employees[i].name,
               employees[i].email,
               employees[i].phone,
               employees[i].department,
               employees[i].salary,
               employees[i].age);
    }
    
    printf("\nTotal employees: %d\n", employee_count);
    wait_for_enter();
}

// Search for an employee
void search_employee() {
    clear_screen();
    printf("╔══════════════════════════════════════════════════════════════╗\n");
    printf("║                      SEARCH EMPLOYEE                         ║\n");
    printf("╚══════════════════════════════════════════════════════════════╝\n\n");
    
    printf("Search by:\n");
    printf("1. ID\n");
    printf("2. Name\n");
    printf("3. Email\n");
    printf("4. Department\n");
    
    int search_choice = get_valid_int("Enter search choice (1-4): ", 1, 4);
    char search_term[100];
    int found = 0;
    
    switch (search_choice) {
        case 1: {
            int search_id = get_valid_int("Enter employee ID: ", 1, 999999);
            printf("\nSearch Results:\n");
            printf("═══════════════════════════════════════════════════════════════════════════════════════════════════════\n");
            printf("%-5s %-20s %-25s %-15s %-15s %-10s %-5s\n", 
                   "ID", "Name", "Email", "Phone", "Department", "Salary", "Age");
            printf("═══════════════════════════════════════════════════════════════════════════════════════════════════════\n");
            
            for (int i = 0; i < employee_count; i++) {
                if (employees[i].id == search_id) {
                    printf("%-5d %-20s %-25s %-15s %-15s $%-9.2f %-5d\n",
                           employees[i].id, employees[i].name, employees[i].email,
                           employees[i].phone, employees[i].department, employees[i].salary, employees[i].age);
                    found = 1;
                    break;
                }
            }
            break;
        }
        case 2: {
            get_valid_string("Enter name to search: ", search_term, 100);
            printf("\nSearch Results:\n");
            printf("═══════════════════════════════════════════════════════════════════════════════════════════════════════\n");
            printf("%-5s %-20s %-25s %-15s %-15s %-10s %-5s\n", 
                   "ID", "Name", "Email", "Phone", "Department", "Salary", "Age");
            printf("═══════════════════════════════════════════════════════════════════════════════════════════════════════\n");
            
            for (int i = 0; i < employee_count; i++) {
                if (strstr(employees[i].name, search_term) != NULL) {
                    printf("%-5d %-20s %-25s %-15s %-15s $%-9.2f %-5d\n",
                           employees[i].id, employees[i].name, employees[i].email,
                           employees[i].phone, employees[i].department, employees[i].salary, employees[i].age);
                    found = 1;
                }
            }
            break;
        }
        case 3: {
            get_valid_string("Enter email to search: ", search_term, 100);
            printf("\nSearch Results:\n");
            printf("═══════════════════════════════════════════════════════════════════════════════════════════════════════\n");
            printf("%-5s %-20s %-25s %-15s %-15s %-10s %-5s\n", 
                   "ID", "Name", "Email", "Phone", "Department", "Salary", "Age");
            printf("═══════════════════════════════════════════════════════════════════════════════════════════════════════\n");
            
            for (int i = 0; i < employee_count; i++) {
                if (strstr(employees[i].email, search_term) != NULL) {
                    printf("%-5d %-20s %-25s %-15s %-15s $%-9.2f %-5d\n",
                           employees[i].id, employees[i].name, employees[i].email,
                           employees[i].phone, employees[i].department, employees[i].salary, employees[i].age);
                    found = 1;
                }
            }
            break;
        }
        case 4: {
            get_valid_string("Enter department to search: ", search_term, 100);
            printf("\nSearch Results:\n");
            printf("═══════════════════════════════════════════════════════════════════════════════════════════════════════\n");
            printf("%-5s %-20s %-25s %-15s %-15s %-10s %-5s\n", 
                   "ID", "Name", "Email", "Phone", "Department", "Salary", "Age");
            printf("═══════════════════════════════════════════════════════════════════════════════════════════════════════\n");
            
            for (int i = 0; i < employee_count; i++) {
                if (strstr(employees[i].department, search_term) != NULL) {
                    printf("%-5d %-20s %-25s %-15s %-15s $%-9.2f %-5d\n",
                           employees[i].id, employees[i].name, employees[i].email,
                           employees[i].phone, employees[i].department, employees[i].salary, employees[i].age);
                    found = 1;
                }
            }
            break;
        }
    }
    
    if (!found) {
        printf("No employees found matching your search criteria.\n");
    }
    
    wait_for_enter();
}

// Update employee information
void update_employee() {
    clear_screen();
    printf("╔══════════════════════════════════════════════════════════════╗\n");
    printf("║                     UPDATE EMPLOYEE                          ║\n");
    printf("╚══════════════════════════════════════════════════════════════╝\n\n");
    
    if (employee_count == 0) {
        printf("No employees to update.\n");
        wait_for_enter();
        return;
    }
    
    int emp_id = get_valid_int("Enter employee ID to update: ", 1, 999999);
    int emp_index = -1;
    
    for (int i = 0; i < employee_count; i++) {
        if (employees[i].id == emp_id) {
            emp_index = i;
            break;
        }
    }
    
    if (emp_index == -1) {
        printf("❌ Employee with ID %d not found!\n", emp_id);
        wait_for_enter();
        return;
    }
    
    printf("\nCurrent employee information:\n");
    printf("Name: %s\n", employees[emp_index].name);
    printf("Email: %s\n", employees[emp_index].email);
    printf("Phone: %s\n", employees[emp_index].phone);
    printf("Department: %s\n", employees[emp_index].department);
    printf("Salary: $%.2f\n", employees[emp_index].salary);
    printf("Age: %d\n", employees[emp_index].age);
    
    printf("\nEnter new information (press Enter to keep current value):\n");
    
    char temp[100];
    
    printf("Name (%s): ", employees[emp_index].name);
    fgets(temp, sizeof(temp), stdin);
    temp[strcspn(temp, "\n")] = 0;
    if (strlen(temp) > 0) {
        strncpy(employees[emp_index].name, temp, MAX_NAME_LENGTH - 1);
        employees[emp_index].name[MAX_NAME_LENGTH - 1] = '\0';
    }
    
    do {
        printf("Email (%s): ", employees[emp_index].email);
        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = 0;
        if (strlen(temp) > 0) {
            if (is_valid_email(temp)) {
                strncpy(employees[emp_index].email, temp, MAX_EMAIL_LENGTH - 1);
                employees[emp_index].email[MAX_EMAIL_LENGTH - 1] = '\0';
                break;
            } else {
                printf("❌ Invalid email format! Please use format: user@domain.com\n");
            }
        } else {
            break;
        }
    } while (1);
    
    do {
        printf("Phone (%s): ", employees[emp_index].phone);
        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = 0;
        if (strlen(temp) > 0) {
            if (is_valid_phone(temp)) {
                strncpy(employees[emp_index].phone, temp, MAX_PHONE_LENGTH - 1);
                employees[emp_index].phone[MAX_PHONE_LENGTH - 1] = '\0';
                break;
            } else {
                printf("❌ Invalid phone format! Please use format: +1234567890\n");
            }
        } else {
            break;
        }
    } while (1);
    
    printf("Department (%s): ", employees[emp_index].department);
    fgets(temp, sizeof(temp), stdin);
    temp[strcspn(temp, "\n")] = 0;
    if (strlen(temp) > 0) {
        strncpy(employees[emp_index].department, temp, MAX_DEPARTMENT_LENGTH - 1);
        employees[emp_index].department[MAX_DEPARTMENT_LENGTH - 1] = '\0';
    }
    
    printf("Salary ($%.2f): ", employees[emp_index].salary);
    fgets(temp, sizeof(temp), stdin);
    temp[strcspn(temp, "\n")] = 0;
    if (strlen(temp) > 0) {
        float new_salary = atof(temp);
        if (new_salary >= 0.0 && new_salary <= 1000000.0) {
            employees[emp_index].salary = new_salary;
        }
    }
    
    printf("Age (%d): ", employees[emp_index].age);
    fgets(temp, sizeof(temp), stdin);
    temp[strcspn(temp, "\n")] = 0;
    if (strlen(temp) > 0) {
        int new_age = atoi(temp);
        if (new_age >= 18 && new_age <= 100) {
            employees[emp_index].age = new_age;
        }
    }
    
    printf("\n✅ Employee updated successfully!\n");
    wait_for_enter();
}

// Delete an employee
void delete_employee() {
    clear_screen();
    printf("╔══════════════════════════════════════════════════════════════╗\n");
    printf("║                     DELETE EMPLOYEE                          ║\n");
    printf("╚══════════════════════════════════════════════════════════════╝\n\n");
    
    if (employee_count == 0) {
        printf("No employees to delete.\n");
        wait_for_enter();
        return;
    }
    
    int emp_id = get_valid_int("Enter employee ID to delete: ", 1, 999999);
    int emp_index = -1;
    
    for (int i = 0; i < employee_count; i++) {
        if (employees[i].id == emp_id) {
            emp_index = i;
            break;
        }
    }
    
    if (emp_index == -1) {
        printf("❌ Employee with ID %d not found!\n", emp_id);
        wait_for_enter();
        return;
    }
    
    printf("\nEmployee to delete:\n");
    printf("ID: %d\n", employees[emp_index].id);
    printf("Name: %s\n", employees[emp_index].name);
    printf("Email: %s\n", employees[emp_index].email);
    printf("Department: %s\n", employees[emp_index].department);
    
    char confirm;
    printf("\nAre you sure you want to delete this employee? (y/N): ");
    scanf(" %c", &confirm);
    getchar(); // Clear buffer
    
    if (confirm == 'y' || confirm == 'Y') {
        // Shift remaining employees
        for (int i = emp_index; i < employee_count - 1; i++) {
            employees[i] = employees[i + 1];
        }
        employee_count--;
        printf("\n✅ Employee deleted successfully!\n");
    } else {
        printf("\nDeletion cancelled.\n");
    }
    
    wait_for_enter();
}

// Display statistics
void display_statistics() {
    clear_screen();
    printf("╔══════════════════════════════════════════════════════════════╗\n");
    printf("║                      STATISTICS                              ║\n");
    printf("╚══════════════════════════════════════════════════════════════╝\n\n");
    
    if (employee_count == 0) {
        printf("No employees to display statistics for.\n");
        wait_for_enter();
        return;
    }
    
    // Calculate statistics
    float total_salary = 0;
    float avg_salary = 0;
    float min_salary = employees[0].salary;
    float max_salary = employees[0].salary;
    int total_age = 0;
    float avg_age = 0;
    
    // Department count
    char departments[MAX_EMPLOYEES][MAX_DEPARTMENT_LENGTH];
    int dept_count = 0;
    
    for (int i = 0; i < employee_count; i++) {
        total_salary += employees[i].salary;
        total_age += employees[i].age;
        
        if (employees[i].salary < min_salary) min_salary = employees[i].salary;
        if (employees[i].salary > max_salary) max_salary = employees[i].salary;
        
        // Check if department already exists
        int dept_exists = 0;
        for (int j = 0; j < dept_count; j++) {
            if (strcmp(departments[j], employees[i].department) == 0) {
                dept_exists = 1;
                break;
            }
        }
        if (!dept_exists) {
            strcpy(departments[dept_count++], employees[i].department);
        }
    }
    
    avg_salary = total_salary / employee_count;
    avg_age = (float)total_age / employee_count;
    
    printf("📊 EMPLOYEE STATISTICS\n");
    printf("═══════════════════════════════════════════════════════════════\n");
    printf("Total Employees: %d\n", employee_count);
    printf("Total Departments: %d\n", dept_count);
    printf("\n💰 SALARY STATISTICS\n");
    printf("═══════════════════════════════════════════════════════════════\n");
    printf("Total Salary: $%.2f\n", total_salary);
    printf("Average Salary: $%.2f\n", avg_salary);
    printf("Minimum Salary: $%.2f\n", min_salary);
    printf("Maximum Salary: $%.2f\n", max_salary);
    printf("\n👥 AGE STATISTICS\n");
    printf("═══════════════════════════════════════════════════════════════\n");
    printf("Average Age: %.1f years\n", avg_age);
    printf("\n🏢 DEPARTMENTS\n");
    printf("═══════════════════════════════════════════════════════════════\n");
    
    for (int i = 0; i < dept_count; i++) {
        int dept_emp_count = 0;
        float dept_total_salary = 0;
        
        for (int j = 0; j < employee_count; j++) {
            if (strcmp(departments[i], employees[j].department) == 0) {
                dept_emp_count++;
                dept_total_salary += employees[j].salary;
            }
        }
        
        printf("%s: %d employees, Avg Salary: $%.2f\n", 
               departments[i], dept_emp_count, dept_total_salary / dept_emp_count);
    }
    
    wait_for_enter();
}

// Save data to file
void save_to_file() {
    FILE *file = fopen(FILENAME, "wb");
    if (file == NULL) {
        printf("❌ Error: Could not open file for writing!\n");
        return;
    }
    
    // Write employee count and next_id
    fwrite(&employee_count, sizeof(int), 1, file);
    fwrite(&next_id, sizeof(int), 1, file);
    
    // Write all employees
    fwrite(employees, sizeof(Employee), employee_count, file);
    
    fclose(file);
}

// Load data from file
void load_from_file() {
    FILE *file = fopen(FILENAME, "rb");
    if (file == NULL) {
        // File doesn't exist, start with empty data
        employee_count = 0;
        next_id = 1;
        return;
    }
    
    // Read employee count and next_id
    fread(&employee_count, sizeof(int), 1, file);
    fread(&next_id, sizeof(int), 1, file);
    
    // Read all employees
    fread(employees, sizeof(Employee), employee_count, file);
    
    fclose(file);
}

// Clear screen (cross-platform)
void clear_screen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Wait for user to press Enter
void wait_for_enter() {
    printf("\nPress Enter to continue...");
    getchar();
    getchar(); // Clear any remaining characters
}

// Get valid integer input
int get_valid_int(const char* prompt, int min, int max) {
    int value;
    char input[100];
    
    while (1) {
        printf("%s", prompt);
        fgets(input, sizeof(input), stdin);
        
        if (sscanf(input, "%d", &value) == 1) {
            if (value >= min && value <= max) {
                return value;
            }
        }
        printf("❌ Invalid input! Please enter a number between %d and %d.\n", min, max);
    }
}

// Get valid float input
float get_valid_float(const char* prompt, float min, float max) {
    float value;
    char input[100];
    
    while (1) {
        printf("%s", prompt);
        fgets(input, sizeof(input), stdin);
        
        if (sscanf(input, "%f", &value) == 1) {
            if (value >= min && value <= max) {
                return value;
            }
        }
        printf("❌ Invalid input! Please enter a number between %.1f and %.1f.\n", min, max);
    }
}

// Get valid string input
void get_valid_string(const char* prompt, char* dest, int max_length) {
    char input[100];
    
    while (1) {
        printf("%s", prompt);
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline
        
        if (strlen(input) > 0 && strlen(input) < (size_t)max_length) {
            strcpy(dest, input);
            return;
        }
        printf("❌ Invalid input! Please enter a non-empty string (max %d characters).\n", max_length - 1);
    }
}

// Validate email format
int is_valid_email(const char* email) {
    int at_count = 0;
    int dot_after_at = 0;
    int len = strlen(email);
    
    if (len < 5) return 0; // Minimum: a@b.c
    
    for (int i = 0; i < len; i++) {
        if (email[i] == '@') {
            at_count++;
            if (at_count > 1) return 0; // Only one @ allowed
        } else if (email[i] == '.' && at_count > 0) {
            dot_after_at = 1;
        }
    }
    
    return at_count == 1 && dot_after_at;
}

// Validate phone format
int is_valid_phone(const char* phone) {
    int len = strlen(phone);
    
    if (len < 10) return 0; // Minimum length
    
    // Check if starts with + (international format)
    if (phone[0] == '+') {
        for (int i = 1; i < len; i++) {
            if (!isdigit(phone[i])) return 0;
        }
    } else {
        // Check if all digits
        for (int i = 0; i < len; i++) {
            if (!isdigit(phone[i])) return 0;
        }
    }
    
    return 1;
} 