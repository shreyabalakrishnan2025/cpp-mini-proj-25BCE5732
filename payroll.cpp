/*
 * ============================================================
 *  PROJECT   : Employee Payroll – Salary Slip Generator
 *  LANGUAGE  : C++17
 *  STANDARD  : OOP | STL | File I/O | WebAssembly-Compatible
 * ============================================================
 *
 *  TAX SLAB DOCUMENTATION
 *  -----------------------
 *  Slab 1 : Gross <= 20,000          → 0%  tax
 *  Slab 2 : 20,001 <= Gross <= 50,000 → 10% tax
 *  Slab 3 : 50,001 <= Gross <= 100,000→ 20% tax
 *  Slab 4 : Gross > 100,000          → 30% tax
 *
 *  OT RATE : ₹150 per overtime hour
 *
 *  FILE FORMAT (employees.txt)
 *  ---------------------------
 *  EmpID|Name|BasicPay|OTHours
 *  Example: 101|Alice|45000|8
 * ============================================================
 */

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

// ============================================================
//  CLASS: Employee
//  Responsibility: Store employee data and compute salary
// ============================================================
class Employee {
private:
  int empID;
  std::string name;
  double basicPay;
  double otHours;

public:
  //  OT Rate: ₹150 per hour
  static constexpr double OT_RATE = 150.0;
  Employee() : empID(0), name(""), basicPay(0.0), otHours(0.0) {}

  // ---------------------------------------------------------
  //  Parameterized Constructor
  // ---------------------------------------------------------
  Employee(int id, const std::string &n, double bp, double ot)
      : empID(id), name(n), basicPay(bp), otHours(ot) {}

  // ==========================================================
  //  GETTERS
  // ==========================================================
  int getEmpID() const { return empID; }
  std::string getName() const { return name; }
  double getBasicPay() const { return basicPay; }
  double getOTHours() const { return otHours; }

  // ==========================================================
  //  SETTERS
  // ==========================================================
  void setEmpID(int id) { empID = id; }
  void setName(const std::string &n) { name = n; }
  void setBasicPay(double bp) { basicPay = bp; }
  void setOTHours(double ot) { otHours = ot; }

  // ==========================================================
  //  SALARY CALCULATIONS
  // ==========================================================

  // ----------------------------------------------------------
  //  calculateGross()
  //  Formula: BasicPay + (OTHours × OT_RATE)
  // ----------------------------------------------------------
  double calculateGross() const { return basicPay + (otHours * OT_RATE); }

  // ----------------------------------------------------------
  //  calculateTax()
  //  Applies progressive tax slabs on gross salary:
  //    Slab 1: gross <= 20000        → 0%
  //    Slab 2: 20001–50000           → 10%
  //    Slab 3: 50001–100000          → 20%
  //    Slab 4: gross > 100000        → 30%
  // ----------------------------------------------------------
  double calculateTax() const {
    double gross = calculateGross();
    double tax = 0.0;

    if (gross <= 20000.0) {
      tax = 0.0; // Slab 1: Tax-free
    } else if (gross <= 50000.0) {
      tax = gross * 0.10; // Slab 2: 10%
    } else if (gross <= 100000.0) {
      tax = gross * 0.20; // Slab 3: 20%
    } else {
      tax = gross * 0.30; // Slab 4: 30%
    }

    return tax;
  }

  // ----------------------------------------------------------
  //  calculateNet()
  //  Formula: Gross − Tax
  // ----------------------------------------------------------
  double calculateNet() const { return calculateGross() - calculateTax(); }

  // ----------------------------------------------------------
  //  displayPayslip()
  //  Prints a formatted salary slip to the console
  // ----------------------------------------------------------
  void displayPayslip() const {
    double gross = calculateGross();
    double tax = calculateTax();
    double net = calculateNet();

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\n";
    std::cout << "  ╔══════════════════════════════════════════╗\n";
    std::cout << "  ║         EMPLOYEE SALARY SLIP             ║\n";
    std::cout << "  ╠══════════════════════════════════════════╣\n";
    std::cout << "  ║  Employee ID   : " << std::left << std::setw(24) << empID
              << "║\n";
    std::cout << "  ║  Name          : " << std::left << std::setw(24) << name
              << "║\n";
    std::cout << "  ╠══════════════════════════════════════════╣\n";
    std::cout << "  ║  Basic Pay     : ₹" << std::right << std::setw(22)
              << basicPay << "║\n";
    std::cout << "  ║  OT Hours      :  " << std::right << std::setw(22)
              << otHours << "║\n";
    std::cout << "  ║  OT Rate       : ₹" << std::right << std::setw(22)
              << OT_RATE << "║\n";
    std::cout << "  ║  OT Earnings   : ₹" << std::right << std::setw(22)
              << (otHours * OT_RATE) << "║\n";
    std::cout << "  ╠══════════════════════════════════════════╣\n";
    std::cout << "  ║  Gross Salary  : ₹" << std::right << std::setw(22)
              << gross << "║\n";
    std::cout << "  ║  Tax Deducted  : ₹" << std::right << std::setw(22) << tax
              << "║\n";
    std::cout << "  ╠══════════════════════════════════════════╣\n";
    std::cout << "  ║  NET PAY       : ₹" << std::right << std::setw(22) << net
              << "║\n";
    std::cout << "  ╚══════════════════════════════════════════╝\n";
  }
};

// ============================================================
//  CLASS: PayrollSystem
//  Responsibility: Manage all employees and system operations
// ============================================================
class PayrollSystem {
private:
  std::vector<Employee> employees; // STL container
  const std::string FILE_NAME = "employees.txt";

  // ----------------------------------------------------------
  //  Internal helper: format currency string
  // ----------------------------------------------------------
  std::string formatCurrency(double amount) const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << amount;
    return "\u20B9" + oss.str(); // ₹ prefix
  }

  // ----------------------------------------------------------
  //  Internal helper: print section header
  // ----------------------------------------------------------
  void printHeader(const std::string &title) const {
    std::cout << "\n  ════════════════════════════════════════════\n";
    std::cout << "    " << title << "\n";
    std::cout << "  ════════════════════════════════════════════\n";
  }

  // ----------------------------------------------------------
  //  Internal helper: clear bad cin state
  // ----------------------------------------------------------
  void clearInput() const {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  }

public:
  // ==========================================================
  //  Constructor: auto-loads data from file at startup
  // ==========================================================
  PayrollSystem() { loadFromFile(); }

  // ==========================================================
  //  Destructor: auto-saves data to file on exit
  // ==========================================================
  ~PayrollSystem() { saveToFile(); }

  // ==========================================================
  //  employeeExists()
  //  Returns true if an employee with given EmpID is found
  // ==========================================================
  bool employeeExists(int id) const {
    for (const auto &emp : employees) {
      if (emp.getEmpID() == id)
        return true;
    }
    return false;
  }

  // ==========================================================
  //  getEmployeeIndex()
  //  Returns index in vector for given EmpID, or -1 if not found
  // ==========================================================
  int getEmployeeIndex(int id) const {
    for (int i = 0; i < static_cast<int>(employees.size()); ++i) {
      if (employees[i].getEmpID() == id)
        return i;
    }
    return -1;
  }

  // ==========================================================
  //  addEmployee()
  //  Prompts user for all fields, validates, and inserts
  // ==========================================================
  void addEmployee() {
    printHeader("ADD NEW EMPLOYEE");

    int id;
    std::string name;
    double basicPay, otHours;

    // --- EmpID input & uniqueness check ---
    std::cout << "  Enter Employee ID   : ";
    if (!(std::cin >> id)) {
      std::cout << "  [ERROR] Invalid Employee ID. Must be a number.\n";
      clearInput();
      return;
    }
    if (id <= 0) {
      std::cout << "  [ERROR] Employee ID must be a positive integer.\n";
      clearInput();
      return;
    }
    if (employeeExists(id)) {
      std::cout << "  [ERROR] Employee ID " << id
                << " already exists. No duplicates allowed.\n";
      clearInput();
      return;
    }
    clearInput();

    // --- Name input ---
    std::cout << "  Enter Employee Name : ";
    std::getline(std::cin, name);
    if (name.empty()) {
      std::cout << "  [ERROR] Name cannot be empty.\n";
      return;
    }

    // --- Basic Pay input ---
    std::cout << "  Enter Basic Pay (₹) : ";
    if (!(std::cin >> basicPay) || basicPay < 0.0) {
      std::cout << "  [ERROR] Basic Pay must be a non-negative number.\n";
      clearInput();
      return;
    }

    // --- OT Hours input ---
    std::cout << "  Enter OT Hours      : ";
    if (!(std::cin >> otHours) || otHours < 0.0) {
      std::cout << "  [ERROR] OT Hours must be a non-negative number.\n";
      clearInput();
      return;
    }
    clearInput();

    // --- Insert employee ---
    employees.emplace_back(id, name, basicPay, otHours);
    std::cout << "\n  [SUCCESS] Employee '" << name << "' (ID: " << id
              << ") added successfully.\n";
  }

  // ==========================================================
  //  updateOvertime()
  //  Updates OT hours for an existing employee;
  //  triggers automatic salary recalculation on next display
  // ==========================================================
  void updateOvertime() {
    printHeader("UPDATE OVERTIME HOURS");

    int id;
    std::cout << "  Enter Employee ID   : ";
    if (!(std::cin >> id)) {
      std::cout << "  [ERROR] Invalid Employee ID.\n";
      clearInput();
      return;
    }
    clearInput();

    int idx = getEmployeeIndex(id);
    if (idx == -1) {
      std::cout << "  [ERROR] No employee found with ID " << id << ".\n";
      return;
    }

    double newOT;
    std::cout << "  Current OT Hours    : " << employees[idx].getOTHours()
              << "\n";
    std::cout << "  Enter New OT Hours  : ";
    if (!(std::cin >> newOT) || newOT < 0.0) {
      std::cout << "  [ERROR] OT Hours must be a non-negative number.\n";
      clearInput();
      return;
    }
    clearInput();

    employees[idx].setOTHours(newOT);

    // --- Automatic recalculation (reflected immediately) ---
    std::cout << "\n  [SUCCESS] OT Hours updated. Salary auto-recalculated:\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "    Gross : "
              << formatCurrency(employees[idx].calculateGross()) << "\n";
    std::cout << "    Tax   : " << formatCurrency(employees[idx].calculateTax())
              << "\n";
    std::cout << "    Net   : " << formatCurrency(employees[idx].calculateNet())
              << "\n";
  }

  // ==========================================================
  //  generatePayslip()
  //  Fetches employee by EmpID and displays formatted slip
  // ==========================================================
  void generatePayslip() {
    printHeader("GENERATE SALARY SLIP");

    int id;
    std::cout << "  Enter Employee ID   : ";
    if (!(std::cin >> id)) {
      std::cout << "  [ERROR] Invalid Employee ID.\n";
      clearInput();
      return;
    }
    clearInput();

    int idx = getEmployeeIndex(id);
    if (idx == -1) {
      std::cout << "  [ERROR] No employee found with ID " << id << ".\n";
      return;
    }

    employees[idx].displayPayslip();
  }

  // ==========================================================
  //  showTotalPayout()
  //  Sums net pay of all employees and displays total
  // ==========================================================
  void showTotalPayout() {
    printHeader("TOTAL MONTHLY SALARY PAYOUT");

    if (employees.empty()) {
      std::cout << "  [INFO] No employees in the system.\n";
      return;
    }

    double total = 0.0;
    for (const auto &emp : employees) {
      total += emp.calculateNet();
    }

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "  Total Employees     : " << employees.size() << "\n";
    std::cout << "  Total Net Payout    : " << formatCurrency(total) << "\n";
  }

  // ==========================================================
  //  showHighestPaidEmployee()
  //  Finds and displays the employee with maximum net pay
  // ==========================================================
  void showHighestPaidEmployee() {
    printHeader("HIGHEST PAID EMPLOYEE");

    if (employees.empty()) {
      std::cout << "  [INFO] No employees in the system.\n";
      return;
    }

    // Use STL max_element with lambda comparator
    auto it = std::max_element(employees.begin(), employees.end(),
                               [](const Employee &a, const Employee &b) {
                                 return a.calculateNet() < b.calculateNet();
                               });

    std::cout << "  Highest Net Pay belongs to:\n";
    it->displayPayslip();
  }

  // ==========================================================
  //  displayAllEmployees()
  //  Tabular summary of all employees with salary breakdown
  // ==========================================================
  void displayAllEmployees() {
    printHeader("ALL EMPLOYEES – SALARY SUMMARY");

    if (employees.empty()) {
      std::cout << "  [INFO] No employees in the system.\n";
      return;
    }

    std::cout << std::fixed << std::setprecision(2);

    // --- Table header ---
    std::cout << "\n  " << std::left << std::setw(6) << "ID" << std::left
              << std::setw(20) << "Name" << std::right << std::setw(12)
              << "Basic Pay" << std::right << std::setw(8) << "OT Hrs"
              << std::right << std::setw(13) << "Gross" << std::right
              << std::setw(12) << "Tax" << std::right << std::setw(13)
              << "Net Pay"
              << "\n";
    std::cout << "  " << std::string(84, '-') << "\n";

    for (const auto &emp : employees) {
      std::cout << "  " << std::left << std::setw(6) << emp.getEmpID()
                << std::left << std::setw(20) << emp.getName() << std::right
                << std::setw(12) << emp.getBasicPay() << std::right
                << std::setw(8) << emp.getOTHours() << std::right
                << std::setw(13) << emp.calculateGross() << std::right
                << std::setw(12) << emp.calculateTax() << std::right
                << std::setw(13) << emp.calculateNet() << "\n";
    }
    std::cout << "  " << std::string(84, '-') << "\n";
  }

  // ==========================================================
  //  saveToFile()
  //  Writes all employee records to employees.txt
  //  Format: EmpID|Name|BasicPay|OTHours
  // ==========================================================
  void saveToFile() {
    std::ofstream ofs(FILE_NAME);
    if (!ofs.is_open()) {
      std::cout << "  [ERROR] Could not open file for saving: " << FILE_NAME
                << "\n";
      return;
    }

    for (const auto &emp : employees) {
      ofs << emp.getEmpID() << "|" << emp.getName() << "|" << emp.getBasicPay()
          << "|" << emp.getOTHours() << "\n";
    }

    ofs.close();
    std::cout << "  [SUCCESS] Data saved to '" << FILE_NAME << "'.\n";
  }

  // ==========================================================
  //  loadFromFile()
  //  Reads employee records from employees.txt at startup
  //  Format: EmpID|Name|BasicPay|OTHours
  // ==========================================================
  void loadFromFile() {
    std::ifstream ifs(FILE_NAME);
    if (!ifs.is_open()) {
      // File may not exist on first run — this is normal
      return;
    }

    employees.clear();
    std::string line;

    while (std::getline(ifs, line)) {
      if (line.empty())
        continue;

      std::istringstream iss(line);
      std::string token;
      int id;
      std::string name;
      double basicPay, otHours;

      // Parse pipe-delimited fields
      try {
        std::getline(iss, token, '|');
        id = std::stoi(token);
        std::getline(iss, name, '|');
        std::getline(iss, token, '|');
        basicPay = std::stod(token);
        std::getline(iss, token, '|');
        otHours = std::stod(token);

        employees.emplace_back(id, name, basicPay, otHours);
      } catch (...) {
        std::cout << "  [WARNING] Skipping malformed record in file.\n";
      }
    }

    ifs.close();
    if (!employees.empty()) {
      std::cout << "  [INFO] Loaded " << employees.size()
                << " employee(s) from '" << FILE_NAME << "'.\n";
    }
  }

  // ==========================================================
  //  run()
  //  Main menu loop — runs until user selects Exit (9)
  // ==========================================================
  void run() {
    int choice = 0;

    do {
      std::cout << "\n";
      std::cout << "  ╔══════════════════════════════════════════╗\n";
      std::cout << "  ║     EMPLOYEE PAYROLL MANAGEMENT SYSTEM   ║\n";
      std::cout << "  ╠══════════════════════════════════════════╣\n";
      std::cout << "  ║  1. Add Employee                         ║\n";
      std::cout << "  ║  2. Update Overtime Hours                ║\n";
      std::cout << "  ║  3. Generate Payslip (by EmpID)          ║\n";
      std::cout << "  ║  4. Display Total Monthly Payout         ║\n";
      std::cout << "  ║  5. Display Highest Paid Employee        ║\n";
      std::cout << "  ║  6. Display All Employees                ║\n";
      std::cout << "  ║  7. Save Data to File                    ║\n";
      std::cout << "  ║  8. Load Data from File                  ║\n";
      std::cout << "  ║  9. Exit                                 ║\n";
      std::cout << "  ╚══════════════════════════════════════════╝\n";
      std::cout << "  Enter your choice [1-9] : ";

      if (!(std::cin >> choice)) {
        std::cout << "  [ERROR] Invalid input. Please enter a number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        choice = 0;
        continue;
      }
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

      switch (choice) {
      case 1:
        addEmployee();
        break;
      case 2:
        updateOvertime();
        break;
      case 3:
        generatePayslip();
        break;
      case 4:
        showTotalPayout();
        break;
      case 5:
        showHighestPaidEmployee();
        break;
      case 6:
        displayAllEmployees();
        break;
      case 7:
        saveToFile();
        break;
      case 8:
        loadFromFile();
        break;
      case 9:
        std::cout << "\n  [INFO] Saving data before exit...\n";
        saveToFile();
        std::cout << "  Goodbye! System exiting.\n\n";
        break;
      default:
        std::cout << "  [ERROR] Invalid choice. Select between 1 and 9.\n";
      }

    } while (choice != 9);
  }
};

// ============================================================
//  main()
//  Entry point — instantiates PayrollSystem and runs the loop
// ============================================================
int main() {
  std::cout << "\n  ══════════════════════════════════════════════\n";
  std::cout << "    Welcome to Employee Payroll Manager v1.0\n";
  std::cout << "    OT Rate: ₹150/hr  |  File: employees.txt\n";
  std::cout << "  ══════════════════════════════════════════════\n";

  PayrollSystem payroll; // Constructor auto-loads from file
  payroll.run();         // Start menu loop

  return 0; // Destructor auto-saves to file
}