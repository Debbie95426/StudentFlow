#ifndef COURSE_H
#define COURSE_H
#include <string>
#include <vector>
#include "assignment.h"
#include "classschedule.h"
class Course{
private:
    std::string courseName;
    std::string courseNumber;
    int credit;
    double score;
    std::vector<Assignment> assignments;
    std::vector<ClassSchedule> schedules;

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
    bool addSchedule(int day, int begin, int end, std::string location);

    void displaySchedules();
    bool deleteSchedule(int index);
    bool updateScheduleDay(int index, int newDay);
    bool updateScheduleTime(int index, int newBegin, int newEnd);
    bool updateScheduleLocation(int index, std::string newLocation);

    int getAssignmentCount();
    Assignment& getAssignment(int index);



};
#endif