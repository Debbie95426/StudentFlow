#include <iostream>
#include "task.h"
#include "todolist.h"
#include "assignment.h"
#include "course.h"
#include "CourseManager.h"
using namespace std;

int main(){
    int choice = -1;
    ToDoList todolist;
    while(choice != 0){
        cout << "1. Add Task" << endl; 
        cout << "2. View Tasks" << endl; 
        cout << "3. Complete Task" << endl; 
        cout << "4. Delete Task" << endl; 
        cout << "5. Update Due Date" << endl; 
        cout << "0. Exit" << endl;
        cout << "enter your choice" << endl;
        cin >> choice;

        switch(choice){
            case 1:{
                string taskName;
                string dueDate;
                cin.ignore();
                cout << "Enter task name:" << endl;
                getline(cin, taskName);
                cout << "Enter due date:" << endl;
                getline(cin, dueDate);
                todolist.addTask(taskName, dueDate);
                break;
            }
                
            case 2:
                todolist.displayTasks();
                break;
            case 3:{
                int taskNumber;
                todolist.displayTasks();
                cout << "Enter task number: ";
                cin >> taskNumber;
                if(todolist.completeTask(taskNumber - 1)){
                    cout << "Task completed" << endl;
                }else{
                    cout << "Invalid task number" << endl;
                }
                break;
            }
                
            case 4:{
                
                int taskNumber;
                todolist.displayTasks();
                cout << "Enter task number: ";
                cin >> taskNumber;
                if(todolist.deleteTask(taskNumber - 1)){
                    cout << "Task deleted" << endl;
                }else{
                    cout << "Invalid task number" << endl;
                }
                break;
            }
                
            case 5:{
                int taskNumber;
                string newDate;
                todolist.displayTasks();
                cout << "Enter task number: ";
                cin >> taskNumber;
                cin.ignore();
                cout << "Enter new date";
                getline(cin, newDate);
                if(todolist.updateTaskDueDate(taskNumber - 1, newDate)){
                    cout << "Due date updated" << endl;
                }else{
                    cout << "Invalid task number" << endl;
                }
                break;

            }
                
            case 0:
                break;
            default:
                break;
        }
    }
}