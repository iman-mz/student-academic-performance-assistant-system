#ifndef ACADEMIC_H
#define ACADEMIC_H

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

#define subjCounts 15

struct assessment_evaluation {
    int LabMarks = 0, AssignmentMarks = 0, QuizMarks = 0, TestMarks = 0, FinalExamMarks = 0, creditHours = 0;
    float weight_ass_score = 0, overallScore = 0, gradepoint = 0;
    string subject = "", grade = "";
    bool isOccupied = false; // default is empty
};

struct user {
    string name = "";
    float gpa = 0, totalpoints = 0, totalcredithours = 0;
    assessment_evaluation subjects[subjCounts];
};

// Function declarations (asal dalam main.cpp)
void weight_ass_score(assessment_evaluation &ass);
void grade_determine(float OverallScore, string &grade, float &gradepoint);
void gpa_calc(user &person);
void user_input_subject(user &person);

// Function declarations (dalam extra_features.cpp)
void academic_summary(const user &person);
void status_scholarship_checker(const user &person);

#endif
