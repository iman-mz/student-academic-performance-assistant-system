#include "academic.h"

// Feature 3: Academic Performance Summary
void academic_summary(user &person) {
    cout << "\n=======================================================" << endl;
    cout << "             ACADEMIC PERFORMANCE SUMMARY              " << endl;
    cout << "=======================================================" << endl;
    cout << "Student Name: " << person.name << endl;
    cout << "-------------------------------------------------------" << endl;
    cout << left << setw(15) << "Subject"
         << setw(10) << "Credits"
         << setw(12) << "Score(%)"
         << setw(8) << "Grade"
         << "Grade Point" << endl;
    cout << "-------------------------------------------------------" << endl;

    bool hasSubject = false;
    float totalpoints = 0, totalcredithours = 0;

    for (int i = 0; i < subjCounts; i++) {
        if (person.subjects[i].isOccupied) {
            hasSubject = true;
            cout << left << setw(15) << person.subjects[i].subject
                 << setw(10) << person.subjects[i].creditHours
                 << fixed << setprecision(2) << setw(12) << person.subjects[i].overallScore
                 << setw(8) << person.subjects[i].grade
                 << fixed << setprecision(2) << person.subjects[i].gradepoint << endl;

            totalpoints += (person.subjects[i].gradepoint * person.subjects[i].creditHours);
            totalcredithours += person.subjects[i].creditHours;
        }
    }

    if (hasSubject == false) {
        cout << "No subjects entered yet." << endl;
    } else {
        float gpa = totalpoints / totalcredithours;
        cout << "-------------------------------------------------------" << endl;
        cout << fixed << setprecision(0) << "Total Credit Hours : " << totalcredithours << endl;
        cout << fixed << setprecision(2) << "Total Grade Points : " << totalpoints << endl;
        cout << fixed << setprecision(2) << "GPA                : " << gpa << endl;
    }
    cout << "=======================================================" << endl;
}

// Feature 4: Academic Status & Scholarship Eligibility Checker
void status_scholarship_checker(user &person) {
    cout << "\n=======================================================" << endl;
    cout << "      ACADEMIC STATUS & SCHOLARSHIP ELIGIBILITY        " << endl;
    cout << "=======================================================" << endl;

    float gpa = 0, totalcredithours = 0;
    char choice;

    // Kira siap-siap kalau user dah pernah masuk subjek
    for (int i = 0; i < subjCounts; i++) {
        if (person.subjects[i].isOccupied) {
            gpa += (person.subjects[i].gradepoint * person.subjects[i].creditHours);
            totalcredithours += person.subjects[i].creditHours;
        }
    }

    if (totalcredithours > 0) {
        gpa = gpa / totalcredithours;
        cout << fixed << setprecision(2) << "Your recorded GPA: " << gpa << endl;
        cout << fixed << setprecision(0) << "Total Credit Hours: " << totalcredithours << endl;
        cout << "Use this GPA? (Y/N): ";
        cin >> choice;
    } else {
        choice = 'N';
    }

    // Kalau user pilih N atau belum masuk subjek, minta input manual
    if (choice == 'N' || choice == 'n') {
        do {
            cout << "Enter your GPA (0.00 - 4.00): ";
            cin >> gpa;
            if (gpa < 0.0 || gpa > 4.0)
                cout << "Invalid GPA, please try again. ";
        } while (gpa < 0.0 || gpa > 4.0);

        do {
            cout << "Enter your Total Credit Hours: ";
            cin >> totalcredithours;
            if (totalcredithours <= 0)
                cout << "Invalid credit hours, please try again. ";
        } while (totalcredithours <= 0);
    }

    char repeat;
    do {
        cout << "Did you repeat any subject this semester? (Y/N): ";
        cin >> repeat;
    } while (repeat != 'Y' && repeat != 'y' && repeat != 'N' && repeat != 'n');

    string status, scholarship;

    if (gpa >= 3.67 && totalcredithours >= 12 && (repeat == 'N' || repeat == 'n')) {
        status = "Dean's List (Anugerah Dekan)";
        scholarship = "Eligible for Full Merit Scholarship";
    } else if (gpa >= 3.50 && totalcredithours >= 12) {
        status = "High Merit Standing";
        scholarship = "Eligible for Partial Merit Scholarship";
    } else if (gpa >= 2.00) {
        status = "Good Academic Standing (KB)";
        scholarship = "Not Eligible (Need GPA 3.50 & 12 credits)";
    } else if (gpa >= 1.50) {
        status = "Academic Probation (KS)";
        scholarship = "Ineligible";
    } else {
        status = "Critical Failure Risk (KG)";
        scholarship = "Ineligible";
    }

    cout << "\n--- RESULT ---" << endl;
    cout << fixed << setprecision(2) << "GPA               : " << gpa << endl;
    cout << "Academic Status   : " << status << endl;
    cout << "Scholarship       : " << scholarship << endl;
    cout << "=======================================================" << endl;
}
