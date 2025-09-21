// Mini Gradebook Project
// Manages grades with counter controlled and sentinel controlled inputs
// Calculates average, highest, and lowest grades as well as pass or fail status
#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Stores name and grade
struct Student {
    string name;
    int grade;
};

int main() {
    vector<Student> students;
    int choice;
    double total = 0;
    int count = 0;
    int highest = -1, lowest = 101;
    string highName, lowName;

    // Display title and menu for input
    cout << "Mini Gradebook\n";
    cout << "1. Counter-controlled entry\n";
    cout << "2. Sentinel-controlled entry\n";
    cout << "Choose mode: ";
    cin >> choice;

    // Counter control fixed number of students
    if (choice == 1) {
        int n;
        cout << "How many Students? ";
        cin >> n;

        // Loop for n students
        for (int i = 0; i < n; i++) {
            Student s;
            cout << "Enter Student's Name: ";
            cin >> s.name;

            cout << "Enter Student's Grade (0-100): ";
            cin >> s.grade;

            // Grade validation
            if (s.grade < 0 || s.grade > 100) {
                cout << "Invalid grade. Try again.\n";
                i--; // repeat this iteration
                continue;
            }

            // Stores student info 
            students.push_back(s);
            total += s.grade;
            count++;

            // Update highest grade and name
            if (s.grade > highest) {
                highest = s.grade;
                highName = s.name;
            }

            // Update lowest grade and name
            if (s.grade < lowest) {
                lowest = s.grade;
                lowName = s.name;
            }
        }
    } 
    // Sentinel control can input until "DONE"    
    else if (choice == 2) {
        while (true) {
            Student s;
            cout << "Enter name (or DONE to quit): ";
            cin >> s.name;
            if (s.name == "DONE") break;

            cout << "Enter grade (0-100): ";
            cin >> s.grade;

            // Grade validation
            if (s.grade < 0 || s.grade > 100) {
                cout << "Invalid grade. Try again.\n";
                continue;
            }

            // Stores student info and updates
            students.push_back(s);
            total += s.grade;
            count++;

            // Updates highest grade and name
            if (s.grade > highest) {
                highest = s.grade;
                highName = s.name;
            }

            // Updates lowest grade
            if (s.grade < lowest) {
                lowest = s.grade;
                lowName = s.name;
            }
        }
    } else {
        cout << "Invalid choice.\n";
        return 0;
    }

    // Displays results
    if (count > 0) {
        double average = total / count;
        cout << "\nClass average: " << average << endl;
        cout << "Highest: " << highName << " (" << highest << ")\n";
        cout << "Lowest: " << lowName << " (" << lowest << ")\n";

        cout << "\nStudent Results:\n";
        for (auto s : students) {
            cout << s.name << " - " << s.grade << " - ";
            if (s.grade >= 60)
                cout << "Pass";
            else
                cout << "Fail";
            cout << endl;
        }
    } else {
        cout << "No students entered.\n";
    }

    return 0;
}
