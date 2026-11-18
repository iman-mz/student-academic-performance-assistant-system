/*
    this is a copy of main.cpp, but towards a more simlper design
*/

# include <iostream>
# include <iomanip>
using namespace std;

void weight_ass_score();
void gpa_calc();

int LabMarks = 0;
int QuizMarks = 0;
int AssignmentMarks = 0;
int TestMarks = 0;
int FinalExamMarks = 0;

void weight_ass_score(){
    
    // initialise variables
    string grade;
    float gradepoint;

    // Input your assessment scores
    do{ 
    // Enter your lab marks
    cout << "Enter your lab marks: ";
    cin >> LabMarks;
    
    if (LabMarks <0 || LabMarks>100){
        cout << "Invalid lab marks, please try again. ";
    }
    } while (LabMarks <0 || LabMarks>100);

    do{ 
    // Enter your quiz marks
    cout << "Enter your quiz marks: ";
    cin >> QuizMarks;
    
    if (QuizMarks <0 || QuizMarks>100){
        cout << "Invalid quiz marks, please try again. ";
    }
    } while (QuizMarks <0 || QuizMarks>100); 

    do{ 
    // Enter your assignment marks
    cout << "Enter your assignment marks: ";
    cin >> AssignmentMarks;
    
    if (AssignmentMarks <0 || AssignmentMarks>100){
        cout << "Invalid assignment marks, please try again. ";
    }
    } while (AssignmentMarks <0 || AssignmentMarks>100); 

    do{ 
    // Enter your quiz marks
    cout << "Enter your test marks: ";
    cin >> TestMarks;
    
    if (TestMarks <0 || TestMarks>100)
        cout << "Invalid test marks, please try again. ";
    } while (TestMarks <0 || TestMarks>100); 

    do{ 
    // Enter your final exam marks
    cout << "Enter your final exam marks: ";
    cin >> FinalExamMarks;
    
    if (FinalExamMarks <0 || FinalExamMarks>100)
        cout << "Invalid quiz marks, please try again. ";
    } while (FinalExamMarks <0 || FinalExamMarks>100); 

    // calculate based on all scores
    float LabWeightedScore = (LabMarks/100) * 20;
    float QuizWeightedScore = (QuizMarks/30) * 10;
    float AssignmentWeightedScore = (AssignmentMarks/100) * 20;
    float TestWeightedScore = (TestMarks/50) * 20;
    float FinalExamWeightedScore = (FinalExamMarks/100) * 30;

    float OverallScore = LabWeightedScore + QuizWeightedScore + AssignmentWeightedScore + TestWeightedScore + FinalExamWeightedScore;

    // determine grade from overall score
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

    // display grade, gradepoint and overall score
    cout << "Overall Score: " << static_cast<int>(OverallScore);
    cout << "Grade: " << grade;
    cout << fixed << setprecision(2) << "Grade point: " << gradepoint;
}     

// shorter if-else statement - question ? true : false;

void gpa_calc(){
    
}