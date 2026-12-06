#include "todolist.h"
#include <iostream>
using namespace std;
//don't need to build a constructor, because just one variable member,
// and vector defalut empty, let c++ build default constructor.
void ToDoList::addTask(string taskName, string dueDate){
    Task newTask(taskName, dueDate);
    tasks.push_back(newTask);
}

void ToDoList::displayTasks(){
    for(int i = 0; i < tasks.size(); i++){
        cout << i + 1 << ". " << tasks[i].getTaskName() << " | " << tasks[i].getDueDate() << " | ";
        if(tasks[i].isCompleted() == false){
            cout << "Inconplete" << endl;
        }else{
            cout << "Completed" << endl;
        }
    }
}

bool ToDoList::deleteTask(int index){
    if(index < 0 || index >= tasks.size()){
        return false;
    }
    tasks.erase(tasks.begin() + index);
    return true;
}
bool ToDoList::completeTask(int index){
    if(index < 0 || index >= tasks.size()){
        return false;
    }
    tasks[index].markComplete();
    return true;
}
bool ToDoList::updateTaskDueDate(int index, string newDate){
    if(index < 0 || index >= tasks.size()){
        return false;
    }
    tasks[index].changeDueDate(newDate);
    return true;
}
