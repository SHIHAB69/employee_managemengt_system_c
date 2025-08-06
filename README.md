# 📋 Employee Management System (CLI)

A complete command-line interface (CLI) based employee management system written in C programming language. This system provides comprehensive employee data management capabilities with a user-friendly interface.

## 🚀 Features

### Core Functionality
- ✅ **Add Employees** - Add new employees with validation
- ✅ **View All Employees** - Display all employees in a formatted table
- ✅ **Search Employees** - Search by ID, name, email, or department
- ✅ **Update Employees** - Modify existing employee information
- ✅ **Delete Employees** - Remove employees with confirmation
- ✅ **Statistics** - View comprehensive employee statistics
- ✅ **Data Persistence** - Save and load data from binary file

### Data Validation
- ✅ **Email Validation** - Ensures proper email format (user@domain.com)
- ✅ **Phone Validation** - Supports international format (+1234567890) or local format
- ✅ **Input Validation** - Validates all user inputs with proper ranges
- ✅ **Data Integrity** - Prevents invalid data entry

### User Experience
- ✅ **Beautiful UI** - ASCII art borders and organized layout
- ✅ **Error Handling** - Comprehensive error messages and validation
- ✅ **Cross-platform** - Works on Windows, macOS, and Linux
- ✅ **Responsive Design** - Clear screen management and user prompts

## 📁 Project Structure

```
employee_managemengt_system_c/
├── main.c          # Complete source code (single file)
├── README.md       # This documentation
└── employees.dat   # Data file (created automatically)
```

## 🛠️ Installation & Compilation

### Prerequisites
- GCC compiler (or any C compiler)
- Terminal/Command Prompt

### Compilation Instructions

#### On macOS/Linux:
```bash
gcc -o employee_system main.c
```

#### On Windows:
```bash
gcc -o employee_system.exe main.c
```

### Running the Program

#### On macOS/Linux:
```bash
./employee_system
```

#### On Windows:
```bash
employee_system.exe
```

## 📖 Usage Guide

### Main Menu
The system displays a beautiful ASCII art menu with the following options:

```
╔══════════════════════════════════════════════════════════════╗
║                    EMPLOYEE MANAGEMENT SYSTEM                ║
╠══════════════════════════════════════════════════════════════╣
║  1. Add Employee                                             ║
║  2. View All Employees                                       ║
║  3. Search Employee                                          ║
║  4. Update Employee                                          ║
║  5. Delete Employee                                          ║
║  6. Display Statistics                                       ║
║  7. Save Data                                                ║
║  8. Exit                                                     ║
╚══════════════════════════════════════════════════════════════╝
```

### 1. Adding an Employee
- Select option `1` from the main menu
- Enter employee details:
  - **Name**: Full name (max 50 characters)
  - **Email**: Valid email format (e.g., john@company.com)
  - **Phone**: Phone number (e.g., +1234567890 or 1234567890)
  - **Department**: Department name (max 30 characters)
  - **Salary**: Annual salary (0.0 to 1,000,000.0)
  - **Age**: Employee age (18 to 100)

### 2. Viewing All Employees
- Select option `2` from the main menu
- Displays all employees in a formatted table with columns:
  - ID, Name, Email, Phone, Department, Salary, Age

### 3. Searching Employees
- Select option `3` from the main menu
- Choose search criteria:
  - **ID**: Search by employee ID
  - **Name**: Search by employee name (partial match)
  - **Email**: Search by email address (partial match)
  - **Department**: Search by department (partial match)

### 4. Updating Employees
- Select option `4` from the main menu
- Enter the employee ID to update
- For each field, either:
  - Enter new value
  - Press Enter to keep current value
- All validations apply to new values

### 5. Deleting Employees
- Select option `5` from the main menu
- Enter the employee ID to delete
- Confirm deletion with 'y' or 'Y'
- Employee is permanently removed from the system

### 6. Displaying Statistics
- Select option `6` from the main menu
- View comprehensive statistics including:
  - Total employees and departments
  - Salary statistics (total, average, min, max)
  - Age statistics (average age)
  - Department-wise breakdown

### 7. Saving Data
- Select option `7` from the main menu
- Data is automatically saved to `employees.dat` file
- Confirmation message is displayed

### 8. Exiting the Program
- Select option `8` from the main menu
- Data is automatically saved before exit
- Program terminates gracefully

## 🔧 Technical Details

### Data Structure
```c
typedef struct {
    int id;                              // Unique employee ID
    char name[MAX_NAME_LENGTH];          // Employee name
    char email[MAX_EMAIL_LENGTH];        // Email address
    char phone[MAX_PHONE_LENGTH];        // Phone number
    char department[MAX_DEPARTMENT_LENGTH]; // Department
    float salary;                        // Annual salary
    int age;                            // Employee age
} Employee;
```

### File Storage
- Data is stored in binary format (`employees.dat`)
- File contains:
  - Employee count
  - Next available ID
  - Array of employee structures
- Automatic loading on startup
- Automatic saving on exit

### Validation Rules
- **Email**: Must contain exactly one '@' and at least one '.' after '@'
- **Phone**: Minimum 10 digits, supports '+' prefix for international format
- **Age**: Must be between 18 and 100
- **Salary**: Must be between 0.0 and 1,000,000.0
- **Strings**: Non-empty with maximum length constraints

### System Limits
- **Maximum Employees**: 100
- **Name Length**: 50 characters
- **Email Length**: 100 characters
- **Phone Length**: 15 characters
- **Department Length**: 30 characters

## 🐛 Troubleshooting

### Common Issues

1. **Compilation Error**: Ensure GCC is installed and in PATH
2. **Permission Denied**: Run with appropriate permissions
3. **File Not Found**: Program creates `employees.dat` automatically
4. **Invalid Input**: Follow the validation prompts and enter valid data

### Error Messages
- ❌ **Invalid email format**: Use format like `user@domain.com`
- ❌ **Invalid phone format**: Use format like `+1234567890`
- ❌ **Employee not found**: Check the employee ID
- ❌ **Maximum employees reached**: Delete some employees first

## 🔒 Data Security

- Data is stored locally in binary format
- No network transmission or external dependencies
- Input validation prevents buffer overflow attacks
- File operations include error checking

## 🚀 Future Enhancements

Potential improvements for future versions:
- [ ] Export to CSV/Excel format
- [ ] Advanced search filters
- [ ] Employee photo support
- [ ] Backup and restore functionality
- [ ] User authentication system
- [ ] Audit trail logging
- [ ] Performance optimization for large datasets

## 📝 License

This project is open source and available under the MIT License.

## 🤝 Contributing

Feel free to contribute to this project by:
- Reporting bugs
- Suggesting new features
- Improving documentation
- Optimizing code performance

## 📞 Support

For support or questions:
1. Check this README for common solutions
2. Review the code comments for implementation details
3. Test with sample data to understand functionality

---

**Happy Employee Management! 🎉** 