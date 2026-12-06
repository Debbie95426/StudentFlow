#ifndef TASK_H
#define TASK_H
#include <string>

class Task{
private:
    std::string taskName;
    std::string dueDate;
    bool completed;

public: 
    Task(std::string newName, std::string newDueDate);
    void markComplete();
    bool isCompleted();
    void changeDueDate(std::string newDueDate);
    std::string getTaskName();
    std::string getDueDate();


};

#endif