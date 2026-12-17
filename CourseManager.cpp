#include <iostream>
#include "CourseManager.h"
#include <algorithm>
using namespace std;

void CourseManager::addCourse(string name, string number, int courseCredit){
    Course newCourse(name, number, courseCredit);
    courses.push_back(newCourse); 
}

void CourseManager::displayCourses() {
    if (courses.empty()) {
        cout << "No courses available." << endl;
        return;
    }

    for (int i = 0; i < courses.size(); i++) {
        cout << i + 1 << ". "
             << courses[i].getCourseName() << " | "
             << courses[i].getCourseNumber() << " | "
             << courses[i].getCredit() << " credits | "
             << courses[i].getScore() << "%"
             << endl;
    }
}

bool CourseManager::deleteCourse(int index){
    if(index < 0 || index >= courses.size()){
        return false;
    }
    courses.erase(courses.begin() + index);
    return true;
}

Course& CourseManager::getCourse(int index){
    return courses.at(index);
}

int CourseManager::getCourseCount(){
    return courses.size();
}

int CourseManager::getTotalCredits(){
    int count = 0;
    for(int index = 0; index < courses.size(); index++){
        count = count + courses[index].getCredit();
    }
    return count;
}

void CourseManager::displayUpcomingDeadlines() {
    struct Deadline {
        string courseName;
        string assignmentName;
        string dueDate;
    };

    vector<Deadline> deadlines;

    for (int i = 0; i < courses.size(); i++) {
        for (int j = 0; j < courses[i].getAssignmentCount(); j++) {

            Assignment& assignment = courses[i].getAssignment(j);

            if (!assignment.isCompleted()) {
                Deadline item;

                item.courseName = courses[i].getCourseName();
                item.assignmentName = assignment.getAssignmentName();
                item.dueDate = assignment.getDueDate();

                deadlines.push_back(item);
            }
        }
    }

    sort(deadlines.begin(), deadlines.end(),
        [](const Deadline& a, const Deadline& b) {
            return a.dueDate < b.dueDate;
        }
    );

    cout << "\n===== Upcoming Deadlines =====" << endl;

    if (deadlines.empty()) {
        cout << "No pending assignments." << endl;
        return;
    }

    for (int i = 0; i < deadlines.size(); i++) {
        cout << i + 1 << ". "
             << deadlines[i].dueDate << " | "
             << deadlines[i].courseName << " | "
             << deadlines[i].assignmentName
             << endl;
    }
}

