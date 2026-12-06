#include "assignment.h"
using namespace std;

Assignment::Assignment(string name, string date, double perfectScore){
    assignmentName = name;
    dueDate = date;
    realScore = 0;
    fullScore = perfectScore;
    completed = false;
}

string Assignment::getAssignmentName(){
    return assignmentName;
}

string Assignment::getDueDate(){
    return dueDate;
}

void Assignment::updateDueDate(string newDueDate){
    dueDate = newDueDate;
}

bool Assignment::enterRealScore(double newScore){//but if i get extra credit?
    if(newScore < 0 || newScore > fullScore){
        return false;
    }
    realScore = newScore;
    completed = true;
    return true;
}

double Assignment::getRealScore(){
    return realScore;
}

double Assignment::getFullScore(){
    return fullScore;
}

void Assignment::markComplete(){
    completed = true;
}

bool Assignment::isCompleted(){
    return completed;
}