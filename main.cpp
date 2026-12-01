# include <iostream>
# include <iomanip>
# include <string>
using namespace std;

// declaring global neccessities

# define subjCounts 15

struct assessment_evaluation{
    int LabMarks=0, AssignmentMarks=0, QuizMarks=0, TestMarks=0, FinalExamMarks=0, creditHours=0;
    double overallScore=0, gradepoint=0;
    string subject="", grade="";
    bool isOccupied = false; // default is empty
};

struct user{
    double gpa=0, totalpoints=0;
    int totalcredithours=0, numberOfSubjects=0;
    bool hasGPA = false;
    assessment_evaluation subjects[subjCounts];     // for feature 1
    assessment_evaluation gpaSubjects[subjCounts];  // for feature 2
};

// function declarations
void user_input_subject(user &person);
void weight_ass_score(assessment_evaluation &ass);
void grade_determine(double OverallScore, string& grade, double& gradepoint);
void gpa_calc(user &person);
void performance_summary(user &person);
void status_checker(user &person);

int main(){
    user person; // initialize the user as person
    int choice;
    char confirm;

    do{
        cout << "\n===== STUDENT ACADEMIC PERFORMANCE ASSISTANT SYSTEM =====" << endl;
        cout << "1. Weighted Assessment Score Calculator" << endl;
        cout << "2. GPA Calculator" << endl;
        cout << "3. Academic Performance Summary" << endl;
        cout << "4. Academic Status & Scholarship Eligibility Checker" << endl;
        cout << "5. Exit" << endl;
        cout << "Enter your choice (1 - 5): ";
        cin >> choice;

        switch (choice){
            case 1:
                do{
                    user_input_subject(person);
                    cout << "\nAdd another subject? (N - to exit) ";
                    cin >> confirm;
                } while (confirm != 'N' && confirm != 'n');
                break;
            case 2:
                gpa_calc(person);
                break;
            case 3:
                performance_summary(person);
                break;
            case 4:
                status_checker(person);
                break;
            case 5:
                cout << "Thank you. Goodbye!" << endl;
                break;
            default:
                cout << "Invalid choice, please try again." << endl;
        }
    } while (choice != 5);

    return 0;
}

// feature 1: user input
void user_input_subject(user &person){
    assessment_evaluation ass;
    char confirm;
    int slot = 0;

    // find an empty array slot
    while (slot < subjCounts && person.subjects[slot].isOccupied)
        slot++;

    if (slot == subjCounts){
        cout << "No more space for subjects." << endl;
        return;
    }

    do{
        cout << "\nEnter the subject: ";
        getline(cin >> ws, ass.subject);

        do{
            cout << "Enter your lab marks (0 - 100): ";
            cin >> ass.LabMarks;
            if (ass.LabMarks < 0 || ass.LabMarks > 100)
                cout << "Invalid marks, please try again." << endl;
        } while (ass.LabMarks < 0 || ass.LabMarks > 100);

        do{
            cout << "Enter your quiz marks (0 - 30): ";
            cin >> ass.QuizMarks;
            if (ass.QuizMarks < 0 || ass.QuizMarks > 30)
                cout << "Invalid marks, please try again." << endl;
        } while (ass.QuizMarks < 0 || ass.QuizMarks > 30);

        do{
            cout << "Enter your assignment marks (0 - 100): ";
            cin >> ass.AssignmentMarks;
            if (ass.AssignmentMarks < 0 || ass.AssignmentMarks > 100)
                cout << "Invalid marks, please try again." << endl;
        } while (ass.AssignmentMarks < 0 || ass.AssignmentMarks > 100);

        do{
            cout << "Enter your test marks (0 - 50): ";
            cin >> ass.TestMarks;
            if (ass.TestMarks < 0 || ass.TestMarks > 50)
                cout << "Invalid marks, please try again." << endl;
        } while (ass.TestMarks < 0 || ass.TestMarks > 50);

        do{
            cout << "Enter your final exam marks (0 - 100): ";
            cin >> ass.FinalExamMarks;
            if (ass.FinalExamMarks < 0 || ass.FinalExamMarks > 100)
                cout << "Invalid marks, please try again." << endl;
        } while (ass.FinalExamMarks < 0 || ass.FinalExamMarks > 100);

        // display for confirmation
        cout << "\nOVERVIEW" << endl;
        cout << "Subject: " << ass.subject << endl;
        cout << "Lab marks: " << ass.LabMarks << endl;
        cout << "Quiz marks: " << ass.QuizMarks << endl;
        cout << "Assignment marks: " << ass.AssignmentMarks << endl;
        cout << "Test marks: " << ass.TestMarks << endl;
        cout << "Final exam marks: " << ass.FinalExamMarks << endl;

        cout << "\nAre the information above correct (Enter 'Y' to affirm): ";
        cin >> confirm;
    } while (confirm != 'Y' && confirm != 'y');

    weight_ass_score(ass);
    ass.isOccupied = true;
    person.subjects[slot] = ass;

    cout << fixed << setprecision(2);
    cout << "\nOverall Score: " << ass.overallScore << endl;
    cout << "Grade: " << ass.grade << endl;
    cout << "Grade Point: " << ass.gradepoint << endl;
}

// weighing assessment score
void weight_ass_score(assessment_evaluation &ass){
    // calculate based on all scores
    double LabWeightedScore = (ass.LabMarks / 100.0) * 20;
    double QuizWeightedScore = (ass.QuizMarks / 30.0) * 10;
    double AssignmentWeightedScore = (ass.AssignmentMarks / 100.0) * 20;
    double TestWeightedScore = (ass.TestMarks / 50.0) * 20;
    double FinalExamWeightedScore = (ass.FinalExamMarks / 100.0) * 30;

    ass.overallScore = LabWeightedScore + QuizWeightedScore + AssignmentWeightedScore + TestWeightedScore + FinalExamWeightedScore;

    // + 0.001 so a score like 79.999999 is counted as 80
    grade_determine(ass.overallScore + 0.001, ass.grade, ass.gradepoint);
}

// function to determine grade -- pass by ref for grade and gradepoint
void grade_determine(double OverallScore, string& grade, double& gradepoint){

    if (OverallScore >= 90){
        grade = "A+"; gradepoint = 4.00;
    } else if (OverallScore >= 80){
        grade = "A"; gradepoint = 4.00;
    } else if (OverallScore >= 75){
        grade = "A-"; gradepoint = 3.67;
    } else if (OverallScore >= 70){
        grade = "B+"; gradepoint = 3.33;
    } else if (OverallScore >= 65){
        grade = "B"; gradepoint = 3.00;
    } else if (OverallScore >= 60){
        grade = "B-"; gradepoint = 2.67;
    } else if (OverallScore >= 55){
        grade = "C+"; gradepoint = 2.33;
    } else if (OverallScore >= 50){
        grade = "C"; gradepoint = 2.00;
    } else if (OverallScore >= 45){
        grade = "C-"; gradepoint = 1.67;
    } else if (OverallScore >= 40){
        grade = "D+"; gradepoint = 1.33;
    } else if (OverallScore >= 35){
        grade = "D"; gradepoint = 1.00;
    } else if (OverallScore >= 30){
        grade = "D-"; gradepoint = 0.67;
    } else {
        grade = "E"; gradepoint = 0.00;
    }
}

// feature 2: gpa calculator
void gpa_calc(user &person){
    do{
        cout << "\nEnter the number of subjects (1 - 15): ";
        cin >> person.numberOfSubjects;
    } while (person.numberOfSubjects < 1 || person.numberOfSubjects > subjCounts);

    person.totalpoints = 0;
    person.totalcredithours = 0;

    for (int i = 0; i < person.numberOfSubjects; i++){
        assessment_evaluation sub;

        cout << "\nEnter the subject: ";
        getline(cin >> ws, sub.subject);

        do{
            cout << "Enter the grade (capital letter, A+ to E): ";
            cin >> sub.grade;

            if (sub.grade == "A+" || sub.grade == "A") sub.gradepoint = 4.00;
            else if (sub.grade == "A-") sub.gradepoint = 3.67;
            else if (sub.grade == "B+") sub.gradepoint = 3.33;
            else if (sub.grade == "B")  sub.gradepoint = 3.00;
            else if (sub.grade == "B-") sub.gradepoint = 2.67;
            else if (sub.grade == "C+") sub.gradepoint = 2.33;
            else if (sub.grade == "C")  sub.gradepoint = 2.00;
            else if (sub.grade == "C-") sub.gradepoint = 1.67;
            else if (sub.grade == "D+") sub.gradepoint = 1.33;
            else if (sub.grade == "D")  sub.gradepoint = 1.00;
            else if (sub.grade == "D-") sub.gradepoint = 0.67;
            else if (sub.grade == "E")  sub.gradepoint = 0.00;
            else {
                sub.gradepoint = -1; // marks the grade as invalid
                cout << "Invalid grade." << endl;
            }
        } while (sub.gradepoint < 0);

        do{
            cout << "Enter your credit hours (1 - 30): ";
            cin >> sub.creditHours;
            if (sub.creditHours <= 0 || sub.creditHours > 30)
                cout << "Invalid credit hours." << endl;
        } while (sub.creditHours <= 0 || sub.creditHours > 30);

        person.gpaSubjects[i] = sub;
        person.totalpoints += sub.gradepoint * sub.creditHours;
        person.totalcredithours += sub.creditHours;

        cout << fixed << setprecision(2);
        cout << sub.subject << " | Grade: " << sub.grade << " | Grade Point: " << sub.gradepoint
             << " | Credit Hours: " << sub.creditHours << endl;
    }

    if (person.totalcredithours > 0){
        person.gpa = person.totalpoints / person.totalcredithours;
        person.hasGPA = true;

        cout << "\nTotal Gradepoints: " << person.totalpoints << endl;
        cout << "Total Credit Hours: " << person.totalcredithours << endl;
        cout << "GPA: " << person.gpa << endl;
    } else {
        cout << "Unable to calculate GPA" << endl;
    }
}

// feature 3: academic performance summary
void performance_summary(user &person){
    cout << fixed << setprecision(2);

    if (person.subjects[0].isOccupied){
        cout << "\nWEIGHTED ASSESSMENT SUMMARY" << endl;

        for (int i = 0; i < subjCounts; i++){
            if (person.subjects[i].isOccupied){
                cout << "\nSubject: " << person.subjects[i].subject << endl;
                cout << "Lab Marks: " << person.subjects[i].LabMarks << endl;
                cout << "Quiz Marks: " << person.subjects[i].QuizMarks << endl;
                cout << "Assignment Marks: " << person.subjects[i].AssignmentMarks << endl;
                cout << "Test Marks: " << person.subjects[i].TestMarks << endl;
                cout << "Final Exam Marks: " << person.subjects[i].FinalExamMarks << endl;
                cout << "Overall Score: " << person.subjects[i].overallScore << endl;
                cout << "Grade: " << person.subjects[i].grade << endl;
                cout << "Grade Point: " << person.subjects[i].gradepoint << endl;
            }
        }
    } else {
        cout << "\nWeighted assessment results are not available." << endl;
    }

    if (person.hasGPA){
        cout << "\nGPA SUMMARY" << endl;

        for (int i = 0; i < person.numberOfSubjects; i++){
            cout << "\nSubject: " << person.gpaSubjects[i].subject << endl;
            cout << "Grade: " << person.gpaSubjects[i].grade << endl;
            cout << "Grade Point: " << person.gpaSubjects[i].gradepoint << endl;
            cout << "Credit Hours: " << person.gpaSubjects[i].creditHours << endl;
        }

        cout << "\nTotal Points: " << person.totalpoints << endl;
        cout << "Total Credit Hours: " << person.totalcredithours << endl;
        cout << "Calculated GPA: " << person.gpa << endl;
    } else {
        cout << "\nGPA results are not available." << endl;
    }
}

// feature 4: academic status and scholarship eligibility
void status_checker(user &person){
    double gpa = person.gpa;
    int totalCreditHours = person.totalcredithours;
    char choice = 'N', repeat;
    string status, scholarship;

    cout << fixed << setprecision(2);

    if (person.hasGPA){
        cout << "\nRecorded GPA: " << gpa << endl;
        cout << "Total Credit Hours: " << totalCreditHours << endl;
        cout << "Use this GPA? (Y/N): ";
        cin >> choice;
    }

    if (choice != 'Y' && choice != 'y'){
        do{
            cout << "Enter your GPA (0.00 - 4.00): ";
            cin >> gpa;
            if (gpa < 0 || gpa > 4)
                cout << "Invalid GPA, please try again." << endl;
        } while (gpa < 0 || gpa > 4);

        do{
            cout << "Enter your total credit hours: ";
            cin >> totalCreditHours;
            if (totalCreditHours <= 0)
                cout << "Invalid credit hours, please try again." << endl;
        } while (totalCreditHours <= 0);
    }

    cout << "Did you repeat any subject this semester? (Y/N): ";
    cin >> repeat;

    while (repeat != 'Y' && repeat != 'y' && repeat != 'N' && repeat != 'n'){
        cout << "Invalid input. Please enter Y or N: ";
        cin >> repeat;
    }

    // 3.66999 and 3.49999 avoid decimal rounding errors
    if (gpa >= 3.66999 && totalCreditHours >= 12 && (repeat == 'N' || repeat == 'n')){
        status = "Dean's List (Anugerah Dekan)";
        scholarship = "Eligible for Full Merit Scholarship";
    } else if (gpa >= 3.49999 && totalCreditHours >= 12){
        status = "High Merit Standing";
        scholarship = "Eligible for Partial Merit Scholarship";
    } else if (gpa >= 1.99999){
        status = "Good Academic Standing (KB)";
        scholarship = "Not Eligible (Need GPA 3.50 & 12 credits)";
    } else if (gpa >= 1.49999){
        status = "Academic Probation (KS)";
        scholarship = "Ineligible";
    } else {
        status = "Critical Failure Risk (KG)";
        scholarship = "Ineligible";
    }

    cout << "\nGPA: " << gpa << endl;
    cout << "Academic Status: " << status << endl;
    cout << "Scholarship: " << scholarship << endl;
}
