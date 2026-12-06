#ifndef TODOLIST_H
#define TODOLIST_H
#include "task.h"
#include <vector>
#include <string>
class ToDoList{
private:
    std::vector<Task> tasks;

public:
    void addTask(std::string taskName, std::string dueDate);
    void displayTasks();
    bool deleteTask(int index);
    bool completeTask(int index);
    bool updateTaskDueDate(int index, std::string newDate);

};

#endif