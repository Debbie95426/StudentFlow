#ifndef COURSE_H
#define COURSE_H
#include <string>
#include <vector>
#include "assignment.h"
class Course{
private:
    std::string courseName;
    std::string courseNumber;
    int credit;
    double score;
    std::vector<Assignment> assignments;

public:
    Course(std::string name, std::string number, int courseCredit);
    std::string getCourseName();
    std::string getCourseNumber();
    int getCredit();
    double getScore();
    void updateScore(double newScore);
    void addAssignment(std::string name, std::string date, double perfectScore);
    void displayAssignments();
    bool deleteAssignment(int index);
    bool completeAssignment(int index);
    bool updateAssignmentDueDate(int index, std::string newDate);
    bool recordAssignmentScore(int index, double score);

};
#endif