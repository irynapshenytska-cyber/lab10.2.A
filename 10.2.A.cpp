#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

enum Speciality { KN, IT, ME, FI, TR };

string SpecialityToStr(Speciality s) {
    switch (s) {
    case KN: return "Computer Science";
    case IT: return "Informatics";
    case ME: return "Math & Econ";
    case FI: return "Physics & IT";
    case TR: return "Labor Training";
    default: return "Unknown";
    }
}

union Grades {
    int programming;
    int numericalMethods;
    int pedagogy;
};

struct Student {
    string lastName;
    int course;
    Speciality speciality;
    int physics;
    int math;
    Grades extra;
};

void Create(Student* s, int n) {
    int spec;
    for (int i = 0; i < n; i++) {
        cout << "\nStudent #" << i + 1 << ":\n";
        cout << "Last name: ";
        cin >> s[i].lastName;

        cout << "Course (1-6): ";
        cin >> s[i].course;

        cout << "Spec (0-CS, 1-IT, 2-ME, 3-FI, 4-TR): ";
        cin >> spec;
        s[i].speciality = (Speciality)spec;

        cout << "Physics grade: ";
        cin >> s[i].physics;

        cout << "Math grade: ";
        cin >> s[i].math;

        if (s[i].speciality == KN) {
            cout << "Programming grade: ";
            cin >> s[i].extra.programming;
        }
        else if (s[i].speciality == IT) {
            cout << "Numerical Methods grade: ";
            cin >> s[i].extra.numericalMethods;
        }
        else {
            cout << "Pedagogy grade: ";
            cin >> s[i].extra.pedagogy;
        }
    }
}

void Print(const Student* s, int n) {
    cout << "\n\n==================== STUDENT TABLE ====================\n";

    cout << left
        << setw(5) << "No"
        << setw(15) << "Last Name"
        << setw(6) << "Course"
        << setw(20) << "Speciality"
        << setw(8) << "Phys"
        << setw(10) << "Math"
        << setw(15) << "Programming"
        << setw(17) << "Num. Methods"
        << setw(12) << "Pedagogy"
        << endl;

    for (int i = 0; i < n; i++) {
        cout << setw(5) << i + 1
            << setw(15) << s[i].lastName
            << setw(6) << s[i].course
            << setw(20) << SpecialityToStr(s[i].speciality)
            << setw(8) << s[i].physics
            << setw(10) << s[i].math;

        if (s[i].speciality == KN)
            cout << setw(15) << s[i].extra.programming
            << setw(17) << "-"
            << setw(12) << "-";
        else if (s[i].speciality == IT)
            cout << setw(15) << "-"
            << setw(17) << s[i].extra.numericalMethods
            << setw(12) << "-";
        else
            cout << setw(15) << "-"
            << setw(17) << "-"
            << setw(12) << s[i].extra.pedagogy;

        cout << endl;
    }
}

int main() {
    int n;
    cout << "Enter number of students: ";
    cin >> n;

    Student* students = new Student[n];

    Create(students, n);
    Print(students, n);

    delete[] students;
    return 0;
}