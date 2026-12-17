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

void runAssignmentManagement(Course& course) {
    int choice = -1;

    while (choice != 0) {
        cout << "\n===== Assignment Management =====" << endl;
        cout << "Course: " << course.getCourseName() << endl;
        cout << "1. Add Assignment" << endl;
        cout << "2. View Assignments" << endl;
        cout << "3. Complete Assignment" << endl;
        cout << "4. Delete Assignment" << endl;
        cout << "5. Update Due Date" << endl;
        cout << "6. Record Assignment Score" << endl;
        cout << "0. Return to Course Menu" << endl;
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice." << endl;
            continue;
        }

        switch (choice) {
            case 1: {
                string name;
                string dueDate;
                double fullScore;

                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "Enter assignment name: ";
                getline(cin, name);

                cout << "Enter due date (YYYY-MM-DD): ";
                getline(cin, dueDate);

                cout << "Enter full score: ";

                if (!(cin >> fullScore) || fullScore <= 0) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid full score." << endl;
                    break;
                }

                course.addAssignment(name, dueDate, fullScore);
                cout << "Assignment added." << endl;
                break;
            }

            case 2:
                course.displayAssignments();
                break;

            case 3:
            case 4:
            case 5:
            case 6: {
                int assignmentNumber;

                course.displayAssignments();

                cout << "Enter assignment number: ";

                if (!(cin >> assignmentNumber) ||
                    assignmentNumber <= 0) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid assignment number." << endl;
                    break;
                }

                int index = assignmentNumber - 1;

                if (choice == 3) {
                    if (course.completeAssignment(index)) {
                        cout << "Assignment completed." << endl;
                    } else {
                        cout << "Invalid assignment number." << endl;
                    }
                }

                else if (choice == 4) {
                    if (course.deleteAssignment(index)) {
                        cout << "Assignment deleted." << endl;
                    } else {
                        cout << "Invalid assignment number." << endl;
                    }
                }

                else if (choice == 5) {
                    string newDate;

                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    cout << "Enter new due date (YYYY-MM-DD): ";
                    getline(cin, newDate);

                    if (course.updateAssignmentDueDate(index, newDate)) {
                        cout << "Due date updated." << endl;
                    } else {
                        cout << "Invalid assignment number." << endl;
                    }
                }

                else if (choice == 6) {
                    double score;

                    cout << "Enter assignment score: ";

                    if (!(cin >> score)) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Invalid score." << endl;
                        break;
                    }

                    if (course.recordAssignmentScore(index, score)) {
                        cout << "Score recorded." << endl;
                    } else {
                        cout << "Invalid assignment number or score." << endl;
                    }
                }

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

void runScheduleManagement(Course& course) {
    int choice = -1;

    while (choice != 0) {
        cout << "\n===== Schedule Management =====" << endl;
        cout << "Course: " << course.getCourseName() << endl;
        cout << "1. Add Schedule" << endl;
        cout << "2. View Schedules" << endl;
        cout << "3. Delete Schedule" << endl;
        cout << "4. Update Day" << endl;
        cout << "5. Update Time" << endl;
        cout << "6. Update Location" << endl;
        cout << "0. Return to Course Menu" << endl;
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            if (cin.eof()) return;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice." << endl;
            continue;
        }

        switch (choice) {
            case 1: {
                int day, begin, end;
                string location;

                cout << "Enter day (1=Monday, 7=Sunday): ";
                cin >> day;

                cout << "Enter start time (minutes): ";
                cin >> begin;

                cout << "Enter end time (minutes): ";
                cin >> end;

                if (!cin) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid input." << endl;
                    break;
                }

                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "Enter location: ";
                getline(cin, location);

                if (course.addSchedule(day, begin, end, location)) {
                    cout << "Schedule added." << endl;
                } else {
                    cout << "Invalid day or time." << endl;
                }

                break;
            }

            case 2:
                course.displaySchedules();
                break;

            case 3:
            case 4:
            case 5:
            case 6: {
                int number;

                course.displaySchedules();

                cout << "Enter schedule number: ";

                if (!(cin >> number) || number <= 0) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid schedule number." << endl;
                    break;
                }

                int index = number - 1;
                bool success = false;

                if (choice == 3) {
                    success = course.deleteSchedule(index);
                }

                else if (choice == 4) {
                    int newDay;

                    cout << "Enter new day (1-7): ";

                    if (cin >> newDay) {
                        success = course.updateScheduleDay(index, newDay);
                    }
                }

                else if (choice == 5) {
                    int newBegin, newEnd;

                    cout << "Enter new start time (minutes): ";
                    cin >> newBegin;

                    cout << "Enter new end time (minutes): ";
                    cin >> newEnd;

                    if (cin) {
                        success = course.updateScheduleTime(
                            index, newBegin, newEnd
                        );
                    }
                }

                else if (choice == 6) {
                    string newLocation;

                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    cout << "Enter new location: ";
                    getline(cin, newLocation);

                    if (cin) {
                        success = course.updateScheduleLocation(
                            index, newLocation
                        );
                    }
                }

                if (!cin) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }

                if (success) {
                    cout << "Schedule updated successfully." << endl;
                } else {
                    cout << "Invalid schedule number or input." << endl;
                }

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

void runSelectedCourse(Course& course) {
    int choice = -1;

    while (choice != 0) {
        cout << "\n===== " << course.getCourseName()
             << " =====" << endl;

        cout << "1. Manage Assignments" << endl;
        cout << "2. Manage Class Schedules" << endl;
        cout << "3. Update Course Grade" << endl;
        cout << "0. Return to Course Management" << endl;
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice." << endl;
            continue;
        }

        switch (choice) {
            case 1:
                runAssignmentManagement(course);
                break;

            case 2:
                runScheduleManagement(course);
                break;

            case 3: {
                double newGrade;

                cout << "Enter new course grade: ";

                if (!(cin >> newGrade) ||
                    newGrade < 0 || newGrade > 100) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid grade." << endl;
                    break;
                }

                course.updateScore(newGrade);
                cout << "Course grade updated." << endl;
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

void runCourseManagement(CourseManager& courseManager) {
    int choice = -1;

    while (choice != 0) {
        cout << "\n===== Course Management =====" << endl;
        cout << "1. Add Course" << endl;
        cout << "2. View Courses" << endl;
        cout << "3. Delete Course" << endl;
        cout << "4. Select Course" << endl;
        cout << "5. View Total Credits" << endl;
        cout << "6. View Upcoming Deadlines" << endl;
        cout << "0. Return to Main Menu" << endl;
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice." << endl;
            continue;
        }

        switch (choice) {
            case 1: {
                string name;
                string number;
                int credit;

                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "Enter course name: ";
                getline(cin, name);

                cout << "Enter course number: ";
                getline(cin, number);

                cout << "Enter course credits: ";

                if (!(cin >> credit) || credit <= 0) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid credits." << endl;
                    break;
                }

                courseManager.addCourse(name, number, credit);
                cout << "Course added." << endl;
                break;
            }

            case 2:
                courseManager.displayCourses();
                break;

            case 3: {
                int courseNumber;

                courseManager.displayCourses();

                if (courseManager.getCourseCount() == 0) {
                    break;
                }

                cout << "Enter course number to delete: ";

                if (!(cin >> courseNumber)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid course number." << endl;
                    break;
                }

                if (courseNumber >= 1 &&
                    courseNumber <= courseManager.getCourseCount() &&
                    courseManager.deleteCourse(courseNumber - 1)) {
                    cout << "Course deleted." << endl;
                } else {
                    cout << "Invalid course number." << endl;
                }

                break;
            }

            case 4: {
                int courseNumber;

                courseManager.displayCourses();

                if (courseManager.getCourseCount() == 0) {
                    break;
                }

                cout << "Select a course: ";

                if (!(cin >> courseNumber)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid course number." << endl;
                    break;
                }

                if (courseNumber < 1 ||
                    courseNumber > courseManager.getCourseCount()) {
                    cout << "Invalid course number." << endl;
                    break;
                }

                Course& selectedCourse =
                    courseManager.getCourse(courseNumber - 1);
                runSelectedCourse(selectedCourse);
                break;
            }

            case 5:
                cout << "Total credits: "
                     << courseManager.getTotalCredits() << endl;
                break;

            case 6:
                courseManager.displayUpcomingDeadlines();
                break;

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
    CourseManager courseManager;
    while(choice != 0){
        cout << "1. Add Task" << endl; 
        cout << "2. View Tasks" << endl; 
        cout << "3. Complete Task" << endl; 
        cout << "4. Delete Task" << endl; 
        cout << "5. Update Due Date" << endl;
        cout << "6. Target Grade Calculator" << endl;
        cout << "7. Course and Assignment Tracking" << endl;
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
            
            case 7:
                runCourseManagement(courseManager);
                break;
            case 0:
                break;
            default:
                break;
        }
    }
}