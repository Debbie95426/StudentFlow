#include "task.h"
using namespace std;

Task::Task(string newName, string newDueDate){
    taskName = newName;
    dueDate = newDueDate;
    completed = false;
}

void Task::markComplete(){
    completed = true;
}

bool Task::isCompleted(){
    return completed;
}

void Task::changeDueDate(string newDueDate){
    dueDate = newDueDate;
}

string Task::getTaskName(){
    return taskName;
}

string Task::getDueDate(){
    return dueDate;
}