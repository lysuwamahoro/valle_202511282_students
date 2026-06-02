#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

using namespace std;

class Student
{
public:
    string rollNumber;
    string name;
    int age;

    Student() {}

    Student(string r, string n, int a)
    {
        rollNumber = r;
        name = n;
        age = a;
    }
};

void createFile()
{
    ofstream file("student.txt");

    file << "202312051,lithacynthia,18\n";
    file << "202312052,dessama,18\n";
    file << "202312053,david,20\n";

    file.close();
}

void displayStudents()
{
    ifstream file("student.txt");
    string line;

    cout << "\nALL STUDENTS\n\n";

    while (getline(file, line))
    {
        cout << line << endl;
    }

    file.close();
}

void searchStudent()
{
    string roll;
    cout << "Enter Roll Number: ";
    cin >> roll;

    ifstream file("student.txt");

    string line;
    bool found = false;

    while (getline(file, line))
    {
        stringstream ss(line);

        string r, n, a;
        getline(ss, r, ',');
        getline(ss, n, ',');
        getline(ss, a, ',');

        if (r == roll)
        {
            cout << "\nStudent Found:\n";
            cout << r << "," << n << "," << a << endl;
            found = true;
            break;
        }
    }

    file.close();

    if (!found)
    {
        cout << "Student not found\n";
    }
}

void updateStudent()
{
    string roll;
    cout << "Enter Roll Number to Update: ";
    cin >> roll;

    ifstream file("student.txt");
    vector<Student> students;

    string line;
    bool found = false;

    while (getline(file, line))
    {
        stringstream ss(line);

        string r, n, a;
        getline(ss, r, ',');
        getline(ss, n, ',');
        getline(ss, a, ',');

        int age;
        stringstream convert(a);
        convert >> age;

        Student s(r, n, age);

        if (r == roll)
        {
            cout << "Enter new name: ";
            cin >> s.name;

            cout << "Enter new age: ";
            cin >> s.age;

            found = true;
        }

        students.push_back(s);
    }

    file.close();

    if (!found)
    {
        cout << "Student not found\n";
        return;
    }

    ofstream out("student.txt");

    for (int i = 0; i < students.size(); i++)
    {
        out << students[i].rollNumber << ","
            << students[i].name << ","
            << students[i].age << "\n";
    }

    out.close();

    cout << "Student updated successfully\n";
}

void deleteStudent()
{
    string roll;
    cout << "Enter Roll Number to Delete: ";
    cin >> roll;

    ifstream file("student.txt");
    vector<Student> students;

    string line;
    bool found = false;

    while (getline(file, line))
    {
        stringstream ss(line);

        string r, n, a;
        getline(ss, r, ',');
        getline(ss, n, ',');
        getline(ss, a, ',');

        int age;
        stringstream convert(a);
        convert >> age;

        if (r == roll)
        {
            found = true;
            continue;
        }

        students.push_back(Student(r, n, age));
    }

    file.close();

    if (!found)
    {
        cout << "Student not found\n";
        return;
    }

    ofstream out("student.txt");

    for (int i = 0; i < students.size(); i++)
    {
        out << students[i].rollNumber << ","
            << students[i].name << ","
            << students[i].age << "\n";
    }

    out.close();

    cout << "Student deleted successfully\n";
}

int main()
{
    int choice;

    createFile(); // keeps your required file format

    do
    {
        cout << "\n===== STUDENT SYSTEM =====\n";
        cout << "1. Display All Students\n";
        cout << "2. Search Student\n";
        cout << "3. Update Student\n";
        cout << "4. Delete Student\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            displayStudents();
            break;

        case 2:
            searchStudent();
            break;

        case 3:
            updateStudent();
            break;

        case 4:
            deleteStudent();
            break;

        case 5:
            cout << "Goodbye\n";
            break;

        default:
            cout << "Invalid choice\n";
        }

    } while (choice != 5);

    return 0;
}
