#include <iostream>
#include "CourseManager.h"
using namespace std;

void CourseManager::addCourse(string name, string number, int courseCredit){
    Course newCourse(name, number, courseCredit);
    courses.push_back(newCourse); 
}

void CourseManager::displayCourses(){
    for(int i = 0; i < courses.size(); i++){
        cout << courses[i].getCourseName() << " | " << courses[i].getCourseNumber()
        << " | " << courses[i].getCredit() << " | " << courses[i].getScore() << endl;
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

