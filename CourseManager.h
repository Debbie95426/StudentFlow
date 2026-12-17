#ifndef COURSEMANAGER_H
#define COURSEMANAGER_H
#include "course.h"
#include <vector>
#include <string>
class CourseManager{
private:
    std::vector<Course> courses;
public:
    void addCourse(std::string name, std::string number, int courseCredit);
    void displayCourses();
    bool deleteCourse(int index);
    Course& getCourse(int index);
    int getCourseCount();
    int getTotalCredits();
    void displayUpcomingDeadlines();


};
#endif