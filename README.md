# Pension Disbursement Register

A console-based C++ application designed to manage pension payment records. The system allows users to add pension payments, view payment history, and generate monthly or date-range pension statements.

## Features

- **Add Payment:** Enter pensioner ID, payment month, year, and amount.
- **Display Payments:** View all stored pension payment records in a structured table.
- **Monthly Statement:** Generate a payment statement for a specific pensioner and month.
- **Date Range Statement:** Retrieve payment records between two specified months and years.
- **Duplicate Prevention:** Prevents multiple payment entries for the same pensioner in the same month.
- **Input Validation:** Checks payment details and date ranges before processing.
- **File Handling:** Stores payment records permanently in a text file (`pension.txt`).

## Technologies Used

- C++
- Standard Template Library (STL) headers
- File Handling (`fstream`)
- Output Formatting (`iomanip`)

## C++ Concepts Implemented

This project demonstrates the practical implementation of:

1. Structures (`struct`)
2. Classes and Objects
3. Encapsulation
4. Member Functions
5. Function Overloading
6. File Handling (`ifstream`, `ofstream`)
7. Arrays of Structures
8. Conditional Statements and Loops
9. Input Validation
10. Output Formatting (`setw`, `setprecision`)

## Project Structure

```text
Pension-Disbursement-Register/
│
├── Pension_Disbursement_Register.cpp
├── pension.txt
└── README.md
```

**Note:** `pension.txt` is automatically created when the first payment is added, if it does not already exist.

## How to Run

### 1. Clone the Repository

```bash
git clone <repository-url>
```

### 2. Navigate to the Project Directory

```bash
cd Pension-Disbursement-Register
```

### 3. Compile the Program

Using GCC:

```bash
g++ Pension_Disbursement_Register.cpp -o pension
```

### 4. Execute the Program

**Windows:**
```powershell
.\pension.exe
```

**Linux:**
```bash
./pension
```

## Application Menu

```text
===== PENSION DISBURSEMENT SYSTEM =====

1. Add Payment
2. Display All Payments
3. Monthly Statement
4. Date Range Statement
5. Exit

Enter your choice:
```

## Data Storage

Payment records are stored in `pension.txt` using the following format:

```text
101 12 2026 15000
102 12 2026 18000
103 11 2026 12500
```

Each record contains:

- Pensioner ID
- Payment Month
- Payment Year
- Payment Amount

The application loads previously stored records when it starts.

## Future Improvements

- Pensioner registration and management.
- Update and deactivate pensioner accounts.
- Search payments using pensioner ID.
- Generate printable pension statements.
- Improved input validation and error handling.
- Database integration for better record management.

## Author

**Tanishq Saini**

GitHub: [@sainitanishq12344-stack](https://github.com/sainitanishq12344-stack)

---
