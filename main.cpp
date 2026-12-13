#include <iostream>
#include "task.h"
#include "todolist.h"
#include "assignment.h"
#include "course.h"
#include "CourseManager.h"
#include "targetgradecalculator.h"
#include <vector>
#include <limits>
using namespace std;

void runTargetGradeCalculator() {
    TargetGradeCalculator calculator;

    double target;
    int itemCount;

    cout << "\n===== Target Grade Calculator =====" << endl;

    cout << "Enter target grade: ";
    if (!(cin >> target) || !calculator.setTargetGrade(target)) {
        cout << "Invalid target grade." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cout << "Enter number of grade items: ";
    if (!(cin >> itemCount) || itemCount <= 0) {
        cout << "Invalid number of items." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    vector<double> grades;

    for (int i = 0; i < itemCount; i++) {
        string name;
        double weight;
        double grade;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "\nItem " << i + 1 << endl;

        cout << "Enter name: ";
        getline(cin, name);

        cout << "Enter weight (%): ";
        if (!(cin >> weight)) {
            cout << "Invalid weight." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        cout << "Enter grade (-1 if unknown): ";
        if (!(cin >> grade)) {
            cout << "Invalid grade." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        if (!calculator.addGradeItem(name, weight, grade)) {
            cout << "Invalid grade item." << endl;
            return;
        }

        grades.push_back(grade);
    }

    if (!calculator.validateWeights()) {
        cout << "Total weight must equal 100%." << endl;
        return;
    }

    calculator.displayGradeItems();

    int mode = -1;

    while (mode != 0) {
    cout << "\n===== Calculation Mode =====" << endl;
    cout << "1. Calculate required average" << endl;
    cout << "2. Calculate specific grade" << endl;
    cout << "0. Return to main menu" << endl;
    cout << "Enter your choice: ";

    if (!(cin >> mode)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid choice." << endl;
        return;
    }

    switch (mode) {
        case 1: {
            double requiredGrade =
                calculator.calculateRequiredGrade();

            calculator.displayResult(requiredGrade);
            break;
        }

        case 2: {
            int itemNumber;

            calculator.displayGradeItems();

            cout << "Select an ungraded item number: ";

            if (!(cin >> itemNumber)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid item number." << endl;
                return;
            }

            if (itemNumber < 1 || itemNumber > itemCount) {
                cout << "Invalid item number." << endl;
                return;
            }

            int index = itemNumber - 1;

            if (grades[index] != -1) {
                cout << "This item already has a grade." << endl;
                return;
            }

            vector<double> estimatedGrades = grades;

            for (int i = 0; i < itemCount; i++) {
                if (i != index && grades[i] == -1) {
                    cout << "Enter estimated grade for item "
                         << i + 1 << ": ";

                    if (!(cin >> estimatedGrades[i])) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Invalid estimated grade." << endl;
                        return;
                    }

                    if (estimatedGrades[i] < 0 ||
                        estimatedGrades[i] > 100) {
                        cout << "Grade must be between 0 and 100."
                             << endl;
                        return;
                    }
                }
            }

            double requiredGrade =
                calculator.calculateSpecificGrade(
                    index, estimatedGrades
                );

            calculator.displayResult(requiredGrade);
            break;
        }

        case 0:
            break;

        default:
            cout << "Invalid choice." << endl;
            break;
        }
    }
} 

int main(){
    int choice = -1;
    ToDoList todolist;
    while(choice != 0){
        cout << "1. Add Task" << endl; 
        cout << "2. View Tasks" << endl; 
        cout << "3. Complete Task" << endl; 
        cout << "4. Delete Task" << endl; 
        cout << "5. Update Due Date" << endl;
        cout << "6. Target Grade Calculator" << endl;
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

            case 6:
                runTargetGradeCalculator();
                break;
                
            case 0:
                break;
            default:
                break;
        }
    }
}