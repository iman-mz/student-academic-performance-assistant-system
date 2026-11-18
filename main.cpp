# include <iostream>
# include <iomanip>
using namespace std;

// declaring global neccessities

# define subjCounts 15

struct assessment_evaluation{
    int LabMarks=0, AssignmentMarks=0, QuizMarks=0, TestMarks=0, FinalExamMarks=0, creditHours=0;
    float weight_ass_score=0, overallScore=0, gradepoint=0;
    string subject="", grade=""; 
    bool isOccupied = false; // default is empty
};

struct user{
    string name;
    float gpa=0, totalpoints=0, totalcredithours=0;
    assessment_evaluation subjects[subjCounts];
};

// function declarations
void weight_ass_score(assessment_evaluation &ass);
void grade_determine(float OverallScore, string& grade, float& gradepoint);
void gpa_calc(user &person);
void user_input_subject(user &person);

// 1. request input from user
// 2. store each subjects through structs in an array - array contains:
// 3. pass them through the functions

int main(){
    user person; // initialize the user as person

    char confirm;

    while (true){
        cout << "Entering your subject: " << endl;
        user_input_subject(person); // input user with their scores per subject
        cout << "Add another subject? (N - to exit) ";
        cin >> confirm;
    
        if (confirm =='N' || confirm == 'n')
            break;
    }
    // calculating gpa - must have all info to use
    cout << "GPA Calculator:\n" << endl;
    gpa_calc(person);

    return 0;
}

// user input
void user_input_subject(user &person){
    assessment_evaluation ass;

    // initialise variables
    int LabMarks, QuizMarks, AssignmentMarks, TestMarks, FinalExamMarks, creditHours;
    string subject;
    char confirm;

    while (true){
        do{
            cout << "Enter the subject: ";
            getline(cin >> ws, subject);   
        } while (subject.empty());

        do {
            cout << "Enter your credit hours (1 - 30): ";
            cin >> creditHours;

            if (creditHours <=0 || creditHours >30)
                cout << "Invalid input, please try again. ";
        } while (creditHours <=0 || creditHours >30);

        do{ 
        // Enter your lab marks
        cout << "Enter your lab marks (0 - 100): ";
        cin >> LabMarks;
        
        if (LabMarks <0 || LabMarks>100){
            cout << "Invalid lab marks, please try again. ";
        }
        } while (LabMarks <0 || LabMarks>100);

        do{ 
        // Enter your quiz marks
        cout << "Enter your quiz marks (0 - 30): ";
        cin >> QuizMarks;
        
        if (QuizMarks <0 || QuizMarks>30){
            cout << "Invalid quiz marks, please try again. ";
        }
        } while (QuizMarks <0 || QuizMarks>30); 

        do{ 
        // Enter your assignment marks
        cout << "Enter your assignment marks (0 - 100): ";
        cin >> AssignmentMarks;
        
        if (AssignmentMarks <0 || AssignmentMarks>100){
            cout << "Invalid assignment marks, please try again. ";
        }
        } while (AssignmentMarks <0 || AssignmentMarks>100); 

        do{ 
        // Enter your quiz marks
        cout << "Enter your test marks (0 - 50): ";
        cin >> TestMarks;
        
        if (TestMarks <0 || TestMarks>50)
            cout << "Invalid test marks, please try again. ";
        } while (TestMarks <0 || TestMarks>50); 

        do{ 
        // Enter your final exam marks
        cout << "Enter your final exam marks (0 - 100): ";
        cin >> FinalExamMarks;
        
        if (FinalExamMarks <0 || FinalExamMarks>100)
            cout << "Invalid quiz marks, please try again. ";
        } while (FinalExamMarks <0 || FinalExamMarks>100);

        // display for confirmation
        cout << "\nOVERVIEW" << endl;
        cout << "\nSubject: " << subject << endl;
        cout << "Lab marks: " << LabMarks << endl;
        cout << "Quiz marks: " << QuizMarks << endl;
        cout << "Assignment marks: " << AssignmentMarks << endl;
        cout << "Test marks: " << TestMarks << endl;
        cout << "Final exam marks: " << FinalExamMarks << endl;

        cout << "\nAre the information above correct (Enter 'Y' to affirm): ";
        cin >> confirm;

        if (confirm == 'Y' || confirm == 'y'){
            ass.subject = subject;
            ass.creditHours = creditHours;
            ass.LabMarks = LabMarks;
            ass.QuizMarks = QuizMarks;
            ass.AssignmentMarks = AssignmentMarks;
            ass.TestMarks = TestMarks;
            ass.FinalExamMarks = FinalExamMarks;
            ass.isOccupied = true;

            weight_ass_score(ass);
                
            // Find space with no array slot, then input into person
            for (int count = 0; count < subjCounts; count++){
                if (!person.subjects[count].isOccupied){
                    person.subjects[count] = ass;
                    break;
                }
            }
            break;
        } else{
            cout << "Please re-enter the subject details."; 
        }
    }
}

// weighing assessment score
void weight_ass_score(assessment_evaluation &ass){
    // calculate based on all scores
    float LabWeightedScore = (static_cast<float>(ass.LabMarks) /100) * 20;
    float QuizWeightedScore = (static_cast<float>(ass.QuizMarks)/30) * 10;
    float AssignmentWeightedScore = (static_cast<float>(ass.AssignmentMarks)/100) * 20;
    float TestWeightedScore = (static_cast<float>(ass.TestMarks)/50) * 20;
    float FinalExamWeightedScore = (static_cast<float>(ass.FinalExamMarks)/100) * 30;

    ass.overallScore = LabWeightedScore + QuizWeightedScore + AssignmentWeightedScore + TestWeightedScore + FinalExamWeightedScore;

    grade_determine(ass.overallScore, ass.grade, ass.gradepoint);
}

// function to determine grade -- pass by ref for grade and gradepoint
void grade_determine(float OverallScore, string& grade, float& gradepoint){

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

// function for gpa calculator
void gpa_calc(user &person){
    float totalpoints = 0, totalcredithours = 0;

    for (int i=0; i<subjCounts;i++){
        if(person.subjects[i].isOccupied){
            totalpoints += (person.subjects[i].gradepoint * person.subjects[i].creditHours);
            totalcredithours += person.subjects[i].creditHours;
        }
    }

    if (totalcredithours >0){
        person.gpa = totalpoints/totalcredithours;
        person.totalpoints = totalpoints;
        person.totalcredithours = totalcredithours;

        cout << fixed << setprecision(2) << "GPA: " << person.gpa << endl;
        cout << fixed << setprecision(2) << "Total Gradepoints: " << person.totalpoints << endl;
        cout << fixed << setprecision(0) << "Total Credit Hours: " << person.totalcredithours << endl;
    } else {
        cout << "Invalid input, please try again. ";
    }
}
