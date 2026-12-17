#ifndef ASSIGNMENT_H
#define ASSIGNMENT_H
#include <string>

class Assignment{
private:
    std::string assignmentName;
    std::string dueDate;
    double realScore;
    double fullScore;
    bool completed;

public:
    Assignment(std::string name, std::string date, double perfectScore);
    std::string getAssignmentName();
    std::string getDueDate();
    void updateDueDate(std::string newDueDate);
    bool enterRealScore(double newScore);
    double getRealScore();
    double getFullScore();
    void markComplete();
    bool isCompleted();
    

};
#endif