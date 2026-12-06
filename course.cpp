#include <iostream>
#include <vector>
#include "course.h"
using namespace std;

Course::Course(string name, string number, int courseCredit){
    courseName = name;
    courseNumber = number;
    credit = courseCredit;
    score = 0;
}
string Course::getCourseName(){
    return courseName;
}

string Course::getCourseNumber(){
    return courseNumber;
}

int Course::getCredit(){
    return credit;
}

double Course::getScore(){
    return score;
}

void Course::updateScore(double newScore){
    score = newScore;
}

void Course::addAssignment(string name, string date, double perfectScore){
    Assignment newAssignments(name, date, perfectScore);
    assignments.push_back(newAssignments);
}

void Course::displayAssignments(){
    for(int i = 0; i < assignments.size(); i++){
        cout << assignments[i].getAssignmentName() << " | " << assignments[i].getDueDate()
        << " | " << assignments[i].getRealScore() << "/" << assignments[i].getFullScore()
        << " | ";
        if(assignments[i].isCompleted() == 0){
            cout << "Incomplete" << endl;
        }else{
            cout << "Completed" << endl;
        }
    }
}

bool Course::deleteAssignment(int index){
    if(index < 0 || index >= assignments.size()){
        return false;
    }
    assignments.erase(assignments.begin ()+ index);
    return true;
}

bool Course::completeAssignment(int index){
    if(index < 0 || index >= assignments.size()){
        return false;
    }
    assignments[index].markComplete();
    return true;
}

bool Course::updateAssignmentDueDate(int index, string newDate){
    if(index < 0 || index >= assignments.size()){
        return false;
    }
    assignments[index].updateDueDate(newDate);
    return true;
}

bool Course::recordAssignmentScore(int index, double score){
    if(index < 0 || index >= assignments.size()){
        return false;
    }
    return assignments[index].enterRealScore(score);
}