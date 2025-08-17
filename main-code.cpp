#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <conio.h> // For getch(), might need alternative on other systems

// Defines the Employee class
class Employee {
public:
    int id;
    std::string name;
    std::string designation;
    std::string gender;
    std::string branch;
    float salary;
    std::string presentAddress;
    std::string permanentAddress;
    std::string phone;
    std::string email;

    // A function to display all details of an employee
    void displayAll() {
        std::cout << "\n\n\t\tID : " << id;
        std::cout << "\n\n\t\tNAME : " << name;
        std::cout << "\n\n\t\tDESIGNATION : " << designation;
        std::cout << "\n\n\t\tGENDER : " << gender;
        std::cout << "\n\n\t\tBRANCH : " << branch;
        std::cout << "\n\n\t\tSALARY : " << salary;
        std::cout << "\n\n\t\tPRESENT ADDRESS : " << presentAddress;
        std::cout << "\n\n\t\tPERMANENT ADDRESS : " << permanentAddress;
        std::cout << "\n\n\t\tPHONE : " << phone;
        std::cout << "\n\n\t\tE-MAIL : " << email << "\n\n\t";
        printChar('=', 65);
    }
};

// Function prototypes
void add(std::fstream& file);
void del(std::fstream& file);
void modify(std::fstream& file);
void displayList(std::fstream& file);
void searchRecord(std::fstream& file);
void displayBasic(std::fstream& file);
void basicContact(std::fstream& file);
void mainBranch(std::fstream& file);
void otherBranch(std::fstream& file);
void maleEmp(std::fstream& file);
void femaleEmp(std::fstream& file);
void fromDhaka(std::fstream& file);
void fromOthers(std::fstream& file);
void printChar(char ch, int n);
void printHead();
void welcome();

int main() {
    std::fstream file;
    int option;
    std::string username, password;

    file.open("employeeInfo.txt", std::ios::in | std::ios::out | std::ios::binary);
    if (!file.is_open()) {
        file.open("employeeInfo.txt", std::ios::out | std::ios::binary);
        file.close();
        file.open("employeeInfo.txt", std::ios::in | std::ios::out | std::ios::binary);
        if (!file.is_open()) {
            std::cout << "Can't open file";
            return 0;
        }
    }

    printHead();
    welcome();
    printHead();
    std::cout << "\n\t\t\t\t  Login Screen";
    std::cout << "\n\t\t\t      Enter Your Credential";
    std::cout << "\n\n\n\t\tUsername: ";
    std::cin >> username;
    std::cout << "\n\t\tPassword: ";
    char ch;
    while ((ch = _getch()) != 13) {
        if (ch == 8 && password.length() > 0) {
            std::cout << "\b \b";
            password.pop_back();
        } else if (ch != 8) {
            password.push_back(ch);
            std::cout << "*";
        }
    }

    if (username == "admin" && password == "pass") {
        while (true) {
            printHead();
            std::cout << "\n\t\t\t\tMain Menu\n\n\n";

            std::cout << "\n\n\t\t\t1. Add Employee";
            std::cout << "\n\n\t\t\t2. Delete Employee";
            std::cout << "\n\n\t\t\t3. Modify Employee";
            std::cout << "\n\n\t\t\t4. Display Employee List";
            std::cout << "\n\n\t\t\t5. Search Record";
            std::cout << "\n\n\t\t\t6. Display Basic Info";
            std::cout << "\n\n\t\t\t7. Display Basic Contact Info";
            std::cout << "\n\n\t\t\t8. List of Male Employee";
            std::cout << "\n\n\t\t\t9. List of Female Employee";
            std::cout << "\n\n\t\t\t10. List of Employee From Dhaka";
            std::cout << "\n\n\t\t\t11. List of Employee From Others District";
            std::cout << "\n\n\t\t\t12. List of Employee of Main Branch";
            std::cout << "\n\n\t\t\t13. List of Employee of Others Branch";
            std::cout << "\n\n\t\t\t0. EXIT";

            std::cout << "\n\n\t\tEnter Your Option :--> ";
            std::cin >> option;

            switch (option) {
                case 0:
                    file.close();
                    return 0;
                case 1:
                    add(file);
                    break;
                case 2:
                    del(file);
                    break;
                case 3:
                    modify(file);
                    break;
                case 4:
                    displayList(file);
                    break;
                case 5:
                    searchRecord(file);
                    break;
                case 6:
                    displayBasic(file);
                    break;
                case 7:
                    basicContact(file);
                    break;
                case 8:
                    maleEmp(file);
                    break;
                case 9:
                    femaleEmp(file);
                    break;
                case 10:
                    fromDhaka(file);
                    break;
                case 11:
                    fromOthers(file);
                    break;
                case 12:
                    mainBranch(file);
                    break;
                case 13:
                    otherBranch(file);
                    break;
                default:
                    std::cout << "\n\t\tYou Pressed the wrong key";
                    std::cout << "\n\t\tProgram terminated";
                    _getch();
                    return 0;
            }
        }
    } else {
        std::cout << "\n\t\tLogin Failed";
    }

    file.close();
    return 0;
}

// Welcome Screen
void welcome() {
    std::cout << "\n\n\n\n\n\t\t[ [ [ WELCOME TO OUR EMPLOYEE MANAGEMENT SYSTEM ] ] ]\n\n\n\n\n\n\n\t";
    system("pause");
}

// Printing a character ch n times
void printChar(char ch, int n) {
    for (int i = 0; i < n; ++i) {
        std::cout << ch;
    }
}

// Printing the main header
void printHead() {
    system("cls");
    std::cout << "\t";
    printChar('=', 65);
    std::cout << "\n\t";
    printChar('=', 16);
    std::cout << "[EMPLOYEE] [MANAGEMENT] [SYSTEM]";
    printChar('=', 16);
    std::cout << "\n\t";
    printChar('=', 65);
}

// Adding a new record
void add(std::fstream& file) {
    printHead();
    std::cout << "\n\t\t\t\tAdd Employee";
    char another = 'y';
    Employee e;

    file.seekp(0, std::ios::end);
    while (another == 'y' || another == 'Y') {
        std::cout << "\n\n\t\tEnter ID number: ";
        std::cin >> e.id;
        std::cin.ignore(); // Clear newline from buffer

        std::cout << "\n\n\t\tEnter Full Name of Employee: ";
        std::getline(std::cin, e.name);

        std::cout << "\n\n\t\tEnter Designation: ";
        std::getline(std::cin, e.designation);

        std::cout << "\n\n\t\tEnter Gender: ";
        std::getline(std::cin, e.gender);

        std::cout << "\n\n\t\tEnter Branch: ";
        std::getline(std::cin, e.branch);

        std::cout << "\n\n\t\tEnter Salary: ";
        std::cin >> e.salary;
        std::cin.ignore();

        std::cout << "\n\n\t\tEnter Present Address: ";
        std::getline(std::cin, e.presentAddress);

        std::cout << "\n\n\t\tEnter Permanent Address: ";
        std::getline(std::cin, e.permanentAddress);

        std::cout << "\n\n\t\tEnter Phone: ";
        std::getline(std::cin, e.phone);

        std::cout << "\n\n\t\tEnter E-mail: ";
        std::getline(std::cin, e.email);

        file.write(reinterpret_cast<char*>(&e), sizeof(e));

        std::cout << "\n\n\t\tWant to enter another employee info (Y/N)\t";
        another = _getch();
    }
}

// Deleting a record
void del(std::fstream& file) {
    printHead();
    std::cout << "\n\t\t\t\tDelete Employee";
    Employee e;
    bool found = false;
    int tempId;
    std::fstream tempFile("temp.txt", std::ios::out | std::ios::binary);

    if (!tempFile.is_open()) {
        std::cout << "\n\n\t\t\t\\t!!! ERROR !!!\n\t\t";
        system("pause");
        return;
    }

    std::cout << "\n\n\tEnter ID number of Employee to Delete the Record";
    std::cout << "\n\n\t\t\tID No. : ";
    std::cin >> tempId;

    file.seekg(0, std::ios::beg);
    while (file.read(reinterpret_cast<char*>(&e), sizeof(e))) {
        if (e.id == tempId) {
            found = true;
            std::cout << "\n\tRecord Deleted for\n";
            std::cout << "\n\t\t" << e.name << "\n\n\t\t" << e.branch << "\n\n\t\t" << e.id << "\n\t";
        } else {
            tempFile.write(reinterpret_cast<char*>(&e), sizeof(e));
        }
    }

    file.close();
    tempFile.close();

    remove("employeeInfo.txt");
    rename("temp.txt", "employeeInfo.txt");

    file.open("employeeInfo.txt", std::ios::in | std::ios::out | std::ios::binary);
    if (!file.is_open()) {
        std::cout << "ERROR";
        return;
    }

    if (!found) {
        std::cout << "\n\n\t\t!!!! ERROR RECORD NOT FOUND \n\t";
    }

    printChar('-', 65);
    std::cout << "\n\t";
    system("pause");
}

// Modifying a record
void modify(std::fstream& file) {
    printHead();
    std::cout << "\n\t\t\t\tModify Employee";
    Employee e;
    bool found = false;
    int tempId;

    std::cout << "\n\n\tEnter ID Number of Employee to Modify the Record : ";
    std::cin >> tempId;

    file.seekg(0, std::ios::beg);
    while (file.read(reinterpret_cast<char*>(&e), sizeof(e))) {
        if (e.id == tempId) {
            found = true;
            break;
        }
    }

    if (found) {
        file.seekp(file.tellg() - static_cast<std::streampos>(sizeof(e)));
        std::cout << "\n\n\t\tRecord Found";
        std::cout << "\n\n\t\tEnter New Data for the Record";

        std::cout << "\n\n\t\tEnter ID number: ";
        std::cin >> e.id;
        std::cin.ignore();

        std::cout << "\n\n\t\tEnter Full Name of Employee: ";
        std::getline(std::cin, e.name);

        std::cout << "\n\n\t\tEnter Designation: ";
        std::getline(std::cin, e.designation);

        std::cout << "\n\n\t\tEnter Gender: ";
        std::getline(std::cin, e.gender);

        std::cout << "\n\n\t\tEnter Branch: ";
        std::getline(std::cin, e.branch);

        std::cout << "\n\n\t\tEnter Salary: ";
        std::cin >> e.salary;
        std::cin.ignore();

        std::cout << "\n\n\t\tEnter Present Address: ";
        std::getline(std::cin, e.presentAddress);

        std::cout << "\n\n\t\tEnter Permanent Address: ";
        std::getline(std::cin, e.permanentAddress);

        std::cout << "\n\n\t\tEnter Phone: ";
        std::getline(std::cin, e.phone);

        std::cout << "\n\n\t\tEnter E-mail: ";
        std::getline(std::cin, e.email);

        file.write(reinterpret_cast<char*>(&e), sizeof(e));
    } else {
        std::cout << "\n\n\t!!!! ERROR !!!! RECORD NOT FOUND";
    }

    std::cout << "\n\n\t";
    system("pause");
}

// Displaying the list of all employees
void displayList(std::fstream& file) {
    printHead();
    std::cout << "\n\t\t\t\tList of Employees";
    Employee e;

    file.seekg(0, std::ios::beg);
    while (file.read(reinterpret_cast<char*>(&e), sizeof(e))) {
        e.displayAll();
    }
    std::cout << "\n\n\n\t";
    system("pause");
}

// Searching for a specific record
void searchRecord(std::fstream& file) {
    printHead();
    std::cout << "\n\t\t\t\tSearch Employee";
    Employee e;
    bool found;
    int tempId;
    char another = 'y';

    while (another == 'y' || another == 'Y') {
        found = false;
        std::cout << "\n\n\tEnter ID Number of Employee to search the record : ";
        std::cin >> tempId;
        std::cin.ignore();

        file.seekg(0, std::ios::beg);
        while (file.read(reinterpret_cast<char*>(&e), sizeof(e))) {
            if (e.id == tempId) {
                found = true;
                e.displayAll();
                break;
            }
        }

        if (!found) {
            std::cout << "\n\n\t\t!!!! ERROR RECORD NOT FOUND !!!!";
        }

        std::cout << "\n\n\t\tWant to enter another search (Y/N)";
        another = _getch();
    }
}

// Display basic information
void displayBasic(std::fstream& file) {
    printHead();
    std::cout << "\n\t\t\t\tDisplay Basic Information";
    Employee e;

    file.seekg(0, std::ios::beg);
    while (file.read(reinterpret_cast<char*>(&e), sizeof(e))) {
        std::cout << "\n\n\t\tID : " << e.id;
        std::cout << "\n\n\t\tNAME : " << e.name;
        std::cout << "\n\n\t\tDESIGNATION : " << e.designation;
        std::cout << "\n\n\t\tGENDER : " << e.gender;
        std::cout << "\n\n\t\tBRANCH : " << e.branch;
        std::cout << "\n\n\t\tPHONE : " << e.phone;
        std::cout << "\n\n\t\tE-MAIL : " << e.email << "\n\n\t";
        printChar('=', 65);
    }
    std::cout << "\n\n\n\t";
    system("pause");
}

// Display basic contact information
void basicContact(std::fstream& file) {
    printHead();
    std::cout << "\n\t\t\t\tBasic Contact Information";
    Employee e;

    file.seekg(0, std::ios::beg);
    while (file.read(reinterpret_cast<char*>(&e), sizeof(e))) {
        std::cout << "\n\n\t\tID : " << e.id;
        std::cout << "\n\n\t\tNAME : " << e.name;
        std::cout << "\n\n\t\tDESIGNATION : " << e.designation;
        std::cout << "\n\n\t\tPHONE : " << e.phone;
        std::cout << "\n\n\t\tE-MAIL : " << e.email << "\n\n\t";
        printChar('=', 65);
    }
    std::cout << "\n\n\n\t";
    system("pause");
}

// List of male employees
void maleEmp(std::fstream& file) {
    printHead();
    std::cout << "\n\t\t\t\tList of Male Employee";
    Employee e;

    file.seekg(0, std::ios::beg);
    while (file.read(reinterpret_cast<char*>(&e), sizeof(e))) {
        if (e.gender == "Male" || e.gender == "male") {
            std::cout << "\n\n\t\tID : " << e.id;
            std::cout << "\n\n\t\tNAME : " << e.name;
            std::cout << "\n\n\t\tDESIGNATION : " << e.designation;
            std::cout << "\n\n\t\tPHONE : " << e.phone;
            printChar('-', 65);
        }
    }
    std::cout << "\n\n\n\t";
    printChar('*', 65);
    std::cout << "\n\n\t";
    system("pause");
}

// List of female employees
void femaleEmp(std::fstream& file) {
    printHead();
    std::cout << "\n\t\t\t\tList of Female Employee";
    Employee e;

    file.seekg(0, std::ios::beg);
    while (file.read(reinterpret_cast<char*>(&e), sizeof(e))) {
        if (e.gender == "Female" || e.gender == "female") {
            std::cout << "\n\n\t\tID : " << e.id;
            std::cout << "\n\n\t\tNAME : " << e.name;
            std::cout << "\n\n\t\tDESIGNATION : " << e.designation;
            std::cout << "\n\n\t\tPHONE : " << e.phone;
            printChar('-', 65);
        }
    }
    std::cout << "\n\n\n\t";
    printChar('*', 65);
    std::cout << "\n\n\t";
    system("pause");
}

// List of employees from Dhaka
void fromDhaka(std::fstream& file) {
    printHead();
    std::cout << "\n\t\t\t\tList of Employee From Dhaka";
    Employee e;

    file.seekg(0, std::ios::beg);
    while (file.read(reinterpret_cast<char*>(&e), sizeof(e))) {
        if (e.permanentAddress.find("Dhaka") != std::string::npos ||
            e.permanentAddress.find("dhaka") != std::string::npos ||
            e.permanentAddress.find("DHAKA") != std::string::npos) {
            std::cout << "\n\n\t\tID : " << e.id;
            std::cout << "\n\n\t\tNAME : " << e.name;
            std::cout << "\n\n\t\tDESIGNATION : " << e.designation;
            std::cout << "\n\n\t\tPHONE : " << e.phone;
            std::cout << "\n\n\t\tE-MAIL : " << e.email;
            printChar('=', 65);
        }
    }
    std::cout << "\n\n\n\t";
    system("pause");
}

// List of employees from other districts
void fromOthers(std::fstream& file) {
    printHead();
    std::cout << "\n\t\t\t\tList of Employee From Others District";
    Employee e;

    file.seekg(0, std::ios::beg);
    while (file.read(reinterpret_cast<char*>(&e), sizeof(e))) {
        if (e.permanentAddress.find("Dhaka") == std::string::npos &&
            e.permanentAddress.find("dhaka") == std::string::npos &&
            e.permanentAddress.find("DHAKA") == std::string::npos) {
            std::cout << "\n\n\t\tID : " << e.id;
            std::cout << "\n\n\t\tNAME : " << e.name;
            std::cout << "\n\n\t\tDESIGNATION : " << e.designation;
            std::cout << "\n\n\t\tPHONE : " << e.phone;
            std::cout << "\n\n\t\tE-MAIL : " << e.email;
            printChar('=', 65);
        }
    }
    std::cout << "\n\n\n\t";
    system("pause");
}

// List of employees from the main branch
void mainBranch(std::fstream& file) {
    printHead();
    std::cout << "\n\t\t\t\tList of Employee of Main Branch";
    Employee e;

    file.seekg(0, std::ios::beg);
    while (file.read(reinterpret_cast<char*>(&e), sizeof(e))) {
        if (e.branch == "Main" || e.branch == "main" || e.branch == "MAIN") {
            std::cout << "\n\n\t\tID : " << e.id;
            std::cout << "\n\n\t\tNAME : " << e.name;
            std::cout << "\n\n\t\tDESIGNATION : " << e.designation;
            std::cout << "\n\n\t\tPHONE : " << e.phone;
            std::cout << "\n\n\t\tE-MAIL : " << e.email << "\n\t";
            printChar('=', 65);
        }
    }
    std::cout << "\n\n\n\t";
    system("pause");
}

// List of employees from other branches
void otherBranch(std::fstream& file) {
    printHead();
    std::cout << "\n\t\t\t\tList of Employee of Other Branch";
    Employee e;

    file.seekg(0, std::ios::beg);
    while (file.read(reinterpret_cast<char*>(&e), sizeof(e))) {
        if (e.branch != "Main" && e.branch != "main" && e.branch != "MAIN") {
            std::cout << "\n\n\t\tID : " << e.id;
            std::cout << "\n\n\t\tNAME : " << e.name;
            std::cout << "\n\n\t\tDESIGNATION : " << e.designation;
            std::cout << "\n\n\t\tPHONE : " << e.phone;
            std::cout << "\n\n\t\tE-MAIL : " << e.email << "\n\n\t";
            printChar('=', 65);
        }
    }
    std::cout << "\n\n\n\t";
    system("pause");
}