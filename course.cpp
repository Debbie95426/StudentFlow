#include <iostream>
#include <vector>
#include "course.h"
#include <iomanip>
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

bool Course::addSchedule(int day, int begin, int end, string location) {
    if (day < 1 || day > 7) {
        return false;
    }

    if (begin < 0 || end > 1439 || begin >= end) {
        return false;
    }

    ClassSchedule newSchedule(day, begin, end, location);
    schedules.push_back(newSchedule);

    return true;
}

void Course::displaySchedules() {
    if (schedules.empty()) {
        cout << "No class schedules." << endl;
        return;
    }

    string days[] = {
        "Monday", "Tuesday", "Wednesday",
        "Thursday", "Friday", "Saturday", "Sunday"
    };

    for (int i = 0; i < schedules.size(); i++) {
        cout << i + 1 << ". "
             << days[schedules[i].getDay() - 1] << " | "
             << setfill('0')
             << setw(2) << schedules[i].getStartTime() / 60
             << ":"
             << setw(2) << schedules[i].getStartTime() % 60
             << " - "
             << setw(2) << schedules[i].getEndTime() / 60
             << ":"
             << setw(2) << schedules[i].getEndTime() % 60
             << setfill(' ')
             << " | "
             << schedules[i].getLocation()
             << endl;
    }
}

bool Course::deleteSchedule(int index) {
    if (index < 0 || index >= schedules.size()) {
        return false;
    }

    schedules.erase(schedules.begin() + index);
    return true;
}

bool Course::updateScheduleDay(int index, int newDay) {
    if (index < 0 || index >= schedules.size()) {
        return false;
    }

    return schedules[index].updateDay(newDay);
}

bool Course::updateScheduleTime(int index, int newBegin, int newEnd) {
    if (index < 0 || index >= schedules.size()) {
        return false;
    }

    return schedules[index].updateTime(newBegin, newEnd);
}

bool Course::updateScheduleLocation(int index, string newLocation) {
    if (index < 0 || index >= schedules.size()) {
        return false;
    }

    schedules[index].updateLocation(newLocation);
    return true;
}

int Course::getAssignmentCount() {
    return assignments.size();
}

Assignment& Course::getAssignment(int index) {
    return assignments.at(index);
}