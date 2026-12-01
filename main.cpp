/*
 * Course: SCSE1013 - Fundamental Programming Concepts
 * Assignment: Group Assignment Part A - Student Academic Performance Assistant System
 * Description: Console-based system for weighted assessment calculation, GPA computation,
 *              academic performance summary, and Dean's List/scholarship eligibility.
 */

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// Constants (No magic numbers or #define)
const int MAX_SUBJECTS = 15;
const int MIN_CREDITS = 1;
const int MAX_CREDITS = 30;

const int LAB_MAX = 100;
const int QUIZ_MAX = 30;
const int ASSIGN_MAX = 100;
const int TEST_MAX = 50;
const int FINAL_MAX = 100;

const float LAB_WEIGHT = 20.0;
const float QUIZ_WEIGHT = 10.0;
const float ASSIGN_WEIGHT = 20.0;
const float TEST_WEIGHT = 20.0;
const float FINAL_WEIGHT = 30.0;

const float DEAN_LIST_GPA = 3.67;
const float MERIT_GPA = 3.50;
const float GOOD_STANDING_GPA = 2.00;
const float PROBATION_GPA = 1.50;
const int MIN_FULLTIME_CREDITS = 12;

struct assessment_evaluation {
    int LabMarks = 0, AssignmentMarks = 0, QuizMarks = 0, TestMarks = 0, FinalExamMarks = 0, creditHours = 0;
    float overallScore = 0, gradepoint = 0;
    string subject = "", grade = "";
    bool isOccupied = false;
};

struct user {
    string name;
    float gpa = 0, totalpoints = 0, totalcredithours = 0;
    assessment_evaluation subjects[MAX_SUBJECTS];
};

// Function declarations
void weight_ass_score(assessment_evaluation &ass);
void grade_determine(float OverallScore, string &grade, float &gradepoint);
void gpa_calc(user &person);
void user_input_subject(user &person);
void academic_summary(user &person);
void status_scholarship_checker(user &person);

int main() {
    user person;
    int menuChoice = 0;

    cout << "=========================================================" << endl;
    cout << "     STUDENT ACADEMIC PERFORMANCE ASSISTANT SYSTEM       " << endl;
    cout << "=========================================================" << endl;
    cout << "Enter your name: ";
    getline(cin >> ws, person.name);

    do {
        cout << "\n======================= MAIN MENU =======================" << endl;
        cout << "1. Weighted Assessment Score Calculator" << endl;
        cout << "2. GPA Calculator" << endl;
        cout << "3. Academic Performance Summary" << endl;
        cout << "4. Academic Status & Scholarship Eligibility Checker" << endl;
        cout << "5. Exit" << endl;
        cout << "=========================================================" << endl;
        cout << "Enter your choice (1 - 5): ";
        cin >> menuChoice;

        // Prevent infinite loop if non-numeric input is entered
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            menuChoice = 0;
        }

        switch (menuChoice) {
            case 1: {
                char confirm = 'Y';
                while (confirm != 'N' && confirm != 'n') {
                    cout << "\nEntering your subject: " << endl;
                    user_input_subject(person);
                    cout << "Add another subject? (N - to exit): ";
                    cin >> confirm;
                }
                break;
            }
            case 2:
                cout << "\nGPA Calculator:\n" << endl;
                gpa_calc(person);
                break;

            case 3:
                academic_summary(person);
                break;

            case 4:
                status_scholarship_checker(person);
                break;

            case 5:
                cout << "\nThank you for using the system, " << person.name << ". Goodbye!" << endl;
                break;

            default:
                cout << "\nInvalid choice, please enter 1 - 5." << endl;
                break;
        }
    } while (menuChoice != 5);

    return 0;
}

// Feature 1: Weighted Assessment Score Calculator
void user_input_subject(user &person) {
    assessment_evaluation ass;
    int LabMarks, QuizMarks, AssignmentMarks, TestMarks, FinalExamMarks, creditHours;
    string subject;
    char confirm;
    bool isConfirmed = false;

    while (!isConfirmed) {
        do {
            cout << "Enter the subject: ";
            getline(cin >> ws, subject);
        } while (subject.empty());

        do {
            cout << "Enter your credit hours (" << MIN_CREDITS << " - " << MAX_CREDITS << "): ";
            cin >> creditHours;
            if (creditHours < MIN_CREDITS || creditHours > MAX_CREDITS)
                cout << "Invalid input, please try again. ";
        } while (creditHours < MIN_CREDITS || creditHours > MAX_CREDITS);

        do {
            cout << "Enter your lab marks (0 - " << LAB_MAX << "): ";
            cin >> LabMarks;
            if (LabMarks < 0 || LabMarks > LAB_MAX)
                cout << "Invalid lab marks, please try again. ";
        } while (LabMarks < 0 || LabMarks > LAB_MAX);

        do {
            cout << "Enter your quiz marks (0 - " << QUIZ_MAX << "): ";
            cin >> QuizMarks;
            if (QuizMarks < 0 || QuizMarks > QUIZ_MAX)
                cout << "Invalid quiz marks, please try again. ";
        } while (QuizMarks < 0 || QuizMarks > QUIZ_MAX);

        do {
            cout << "Enter your assignment marks (0 - " << ASSIGN_MAX << "): ";
            cin >> AssignmentMarks;
            if (AssignmentMarks < 0 || AssignmentMarks > ASSIGN_MAX)
                cout << "Invalid assignment marks, please try again. ";
        } while (AssignmentMarks < 0 || AssignmentMarks > ASSIGN_MAX);

        do {
            cout << "Enter your test marks (0 - " << TEST_MAX << "): ";
            cin >> TestMarks;
            if (TestMarks < 0 || TestMarks > TEST_MAX)
                cout << "Invalid test marks, please try again. ";
        } while (TestMarks < 0 || TestMarks > TEST_MAX);

        do {
            cout << "Enter your final exam marks (0 - " << FINAL_MAX << "): ";
            cin >> FinalExamMarks;
            if (FinalExamMarks < 0 || FinalExamMarks > FINAL_MAX)
                cout << "Invalid final exam marks, please try again. ";
        } while (FinalExamMarks < 0 || FinalExamMarks > FINAL_MAX);

        cout << "\nOVERVIEW" << endl;
        cout << "Subject: " << subject << endl;
        cout << "Lab marks: " << LabMarks << endl;
        cout << "Quiz marks: " << QuizMarks << endl;
        cout << "Assignment marks: " << AssignmentMarks << endl;
        cout << "Test marks: " << TestMarks << endl;
        cout << "Final exam marks: " << FinalExamMarks << endl;

        cout << "\nAre the information above correct (Enter 'Y' to affirm): ";
        cin >> confirm;

        if (confirm == 'Y' || confirm == 'y') {
            ass.subject = subject;
            ass.creditHours = creditHours;
            ass.LabMarks = LabMarks;
            ass.QuizMarks = QuizMarks;
            ass.AssignmentMarks = AssignmentMarks;
            ass.TestMarks = TestMarks;
            ass.FinalExamMarks = FinalExamMarks;
            ass.isOccupied = true;

            weight_ass_score(ass);

            cout << fixed << setprecision(2);
            cout << "\n--- WEIGHTED ASSESSMENT RESULT ---" << endl;
            cout << "Overall Score: " << ass.overallScore << endl;
            cout << "Grade        : " << ass.grade << endl;
            cout << "Grade Point  : " << ass.gradepoint << endl;

            // Store in first empty slot without using break
            bool slotFound = false;
            for (int count = 0; count < MAX_SUBJECTS && !slotFound; count++) {
                if (!person.subjects[count].isOccupied) {
                    person.subjects[count] = ass;
                    slotFound = true;
                }
            }
            isConfirmed = true;
        } else {
            cout << "Please re-enter the subject details.\n";
        }
    }
}

// Calculate weighted assessment score
void weight_ass_score(assessment_evaluation &ass) {
    float LabWeightedScore = (static_cast<float>(ass.LabMarks) / LAB_MAX) * LAB_WEIGHT;
    float QuizWeightedScore = (static_cast<float>(ass.QuizMarks) / QUIZ_MAX) * QUIZ_WEIGHT;
    float AssignmentWeightedScore = (static_cast<float>(ass.AssignmentMarks) / ASSIGN_MAX) * ASSIGN_WEIGHT;
    float TestWeightedScore = (static_cast<float>(ass.TestMarks) / TEST_MAX) * TEST_WEIGHT;
    float FinalExamWeightedScore = (static_cast<float>(ass.FinalExamMarks) / FINAL_MAX) * FINAL_WEIGHT;

    ass.overallScore = LabWeightedScore + QuizWeightedScore + AssignmentWeightedScore + TestWeightedScore + FinalExamWeightedScore;

    grade_determine(ass.overallScore, ass.grade, ass.gradepoint);
}

// Determine letter grade and grade point from overall score
void grade_determine(float OverallScore, string &grade, float &gradepoint) {
    if (OverallScore >= 90) {
        grade = "A+"; gradepoint = 4.00;
    } else if (OverallScore >= 80) {
        grade = "A"; gradepoint = 4.00;
    } else if (OverallScore >= 75) {
        grade = "A-"; gradepoint = 3.67;
    } else if (OverallScore >= 70) {
        grade = "B+"; gradepoint = 3.33;
    } else if (OverallScore >= 65) {
        grade = "B"; gradepoint = 3.00;
    } else if (OverallScore >= 60) {
        grade = "B-"; gradepoint = 2.67;
    } else if (OverallScore >= 55) {
        grade = "C+"; gradepoint = 2.33;
    } else if (OverallScore >= 50) {
        grade = "C"; gradepoint = 2.00;
    } else if (OverallScore >= 45) {
        grade = "C-"; gradepoint = 1.67;
    } else if (OverallScore >= 40) {
        grade = "D+"; gradepoint = 1.33;
    } else if (OverallScore >= 35) {
        grade = "D"; gradepoint = 1.00;
    } else if (OverallScore >= 30) {
        grade = "D-"; gradepoint = 0.67;
    } else {
        grade = "E"; gradepoint = 0.00;
    }
}

// Feature 2: GPA Calculator
void gpa_calc(user &person) {
    int numberOfSubjects;
    cout << "Enter number of subjects: ";
    cin >> numberOfSubjects;

    float totalPoints = 0, totalCreditHours = 0;
    int count = 1;

    while (count <= numberOfSubjects) {
        string subject, grade;
        float gradePoint = -1.0;
        int creditHours;

        cout << "\nEnter subject name: ";
        getline(cin >> ws, subject);

        cout << "Enter grade (A+, A, A-, B+, B, B-, C+, C, C-, D+, D, D-, E): ";
        cin >> grade;

        while (gradePoint < 0.0) {
            if (grade == "A+" || grade == "A") gradePoint = 4.00;
            else if (grade == "A-") gradePoint = 3.67;
            else if (grade == "B+") gradePoint = 3.33;
            else if (grade == "B")  gradePoint = 3.00;
            else if (grade == "B-") gradePoint = 2.67;
            else if (grade == "C+") gradePoint = 2.33;
            else if (grade == "C")  gradePoint = 2.00;
            else if (grade == "C-") gradePoint = 1.67;
            else if (grade == "D+") gradePoint = 1.33;
            else if (grade == "D")  gradePoint = 1.00;
            else if (grade == "D-") gradePoint = 0.67;
            else if (grade == "E")  gradePoint = 0.00;
            else {
                cout << "Invalid grade. Enter grade again: ";
                cin >> grade;
            }
        }

        cout << "Enter credit hours: ";
        cin >> creditHours;
        while (creditHours <= 0) {
            cout << "Invalid credit hours. Enter credit hours again: ";
            cin >> creditHours;
        }

        totalPoints = totalPoints + (gradePoint * creditHours);
        totalCreditHours = totalCreditHours + creditHours;

        cout << fixed << setprecision(2);
        cout << "Subject: " << subject << " | Grade: " << grade
             << " | Grade Point: " << gradePoint << " | Credit Hours: " << creditHours << endl;

        // Store into empty slot without using break
        bool slotFound = false;
        for (int i = 0; i < MAX_SUBJECTS && !slotFound; i++) {
            if (!person.subjects[i].isOccupied) {
                person.subjects[i].subject = subject;
                person.subjects[i].grade = grade;
                person.subjects[i].gradepoint = gradePoint;
                person.subjects[i].creditHours = creditHours;
                person.subjects[i].isOccupied = true;
                slotFound = true;
            }
        }

        count = count + 1;
    }

    if (totalCreditHours > 0) {
        float GPA = totalPoints / totalCreditHours;
        person.gpa = GPA;
        person.totalpoints = totalPoints;
        person.totalcredithours = totalCreditHours;

        cout << fixed << setprecision(2);
        cout << "\nTotal Grade Points: " << totalPoints << endl;
        cout << fixed << setprecision(0);
        cout << "Total Credit Hours: " << totalCreditHours << endl;
        cout << fixed << setprecision(2);
        cout << "GPA               : " << GPA << endl;
    } else {
        cout << "Unable to calculate GPA" << endl;
    }
}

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

    for (int i = 0; i < MAX_SUBJECTS; i++) {
        if (person.subjects[i].isOccupied) {
            hasSubject = true;
            cout << left << setw(15) << person.subjects[i].subject
                 << setw(10) << person.subjects[i].creditHours;

            if (person.subjects[i].overallScore > 0) {
                cout << fixed << setprecision(2) << setw(12) << person.subjects[i].overallScore;
            } else {
                cout << setw(12) << "N/A";
            }

            cout << setw(8) << person.subjects[i].grade
                 << fixed << setprecision(2) << person.subjects[i].gradepoint << endl;

            totalpoints += (person.subjects[i].gradepoint * person.subjects[i].creditHours);
            totalcredithours += person.subjects[i].creditHours;
        }
    }

    if (!hasSubject) {
        cout << "No subjects entered yet. Please select Option 1 or 2 first." << endl;
    } else {
        float gpa = totalpoints / totalcredithours;
        cout << "-------------------------------------------------------" << endl;
        cout << fixed << setprecision(0) << "Total Credit Hours : " << totalcredithours << endl;
        cout << fixed << setprecision(2) << "Total Grade Points : " << totalpoints << endl;
        cout << fixed << setprecision(2) << "Overall GPA        : " << gpa << endl;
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

    for (int i = 0; i < MAX_SUBJECTS; i++) {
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

    if (gpa >= DEAN_LIST_GPA && totalcredithours >= MIN_FULLTIME_CREDITS && (repeat == 'N' || repeat == 'n')) {
        status = "Dean's List (Anugerah Dekan)";
        scholarship = "Eligible for Full Merit Scholarship";
    } else if (gpa >= MERIT_GPA && totalcredithours >= MIN_FULLTIME_CREDITS) {
        status = "High Merit Standing";
        scholarship = "Eligible for Partial Merit Scholarship";
    } else if (gpa >= GOOD_STANDING_GPA) {
        status = "Good Academic Standing (KB)";
        scholarship = "Not Eligible (Need GPA 3.50 & 12 credits)";
    } else if (gpa >= PROBATION_GPA) {
        status = "Academic Probation (KS)";
        scholarship = "Ineligible";
    } else {
        status = "Critical Failure Risk (KG)";
        scholarship = "Ineligible";
    }

    cout << "\n--- EVALUATION RESULT ---" << endl;
    cout << fixed << setprecision(2) << "GPA               : " << gpa << endl;
    cout << "Academic Status   : " << status << endl;
    cout << "Scholarship       : " << scholarship << endl;
    cout << "=======================================================" << endl;
}
