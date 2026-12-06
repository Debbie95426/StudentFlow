#include <iostream>
#include "task.h"
#include "todolist.h"
#include "assignment.h"
#include "course.h"
#include "CourseManager.h"
using namespace std;

int main(){
    Task a("intern", "2027");
    cout << a.getTaskName() << endl;
    cout << a.getDueDate() << endl;
    cout << a.isCompleted() << endl;
    a.markComplete();
    cout << a.isCompleted() << endl;
    a.changeDueDate("2027/10/1");
    cout << a.getDueDate() << endl;

    ToDoList b;
    b.addTask("calculus", "2026/12/10");
    b.addTask("hackathon", "2026/12");
    b.deleteTask(0);
    b.completeTask(0);
    b.updateTaskDueDate(0, "2026~2027");
    b.displayTasks();

    Assignment c("Calculus HW", "12/10", 100);
    cout << c.getAssignmentName() << endl;
    cout << c.getDueDate() << endl;
    cout << c.getFullScore() << endl;
    cout << c.isCompleted() << endl;
    cout << c.enterRealScore(85.5) << endl;
    cout << c.enterRealScore(-20) << endl;
    cout << c.enterRealScore(110) << endl;
    cout << c.getRealScore() << endl;
    c.markComplete();
    cout << c.isCompleted() << endl;
    c.updateDueDate("12/15");
    cout << c.getDueDate() << endl;

    Course d("Calculus", "Math 3A", 5);
    cout << d.getScore() << endl;
    d.updateScore(90);
    cout << d.getScore() << endl;
    d.addAssignment("Homework 1", "12/10", 100);
    d.addAssignment("Homework2", "12/15", 50);
    d.recordAssignmentScore(0, 85.5);
    d.recordAssignmentScore(0, 110);
    d.displayAssignments();
    d.updateAssignmentDueDate(1, "12/20");
    d.completeAssignment(1);
    d.displayAssignments();
    d.deleteAssignment(0);
    d.displayAssignments();
    cout << d.deleteAssignment(100) << endl;

    CourseManager manager;

    manager.addCourse("Calculus", "Math 3A", 5);
    manager.addCourse("C++", "CIS 61", 5);
    manager.addCourse("English", "C1000", 4);

    manager.displayCourses();

    cout << "Total courses: " << manager.getCourseCount() << endl;
    cout << "Total credits: " << manager.getTotalCredits() << endl;
    manager.getCourse(0).updateScore(95);
    manager.getCourse(2).updateScore(88);
    manager.displayCourses();
    manager.getCourse(0).addAssignment("HW1", "12/10", 100);
    manager.getCourse(0).addAssignment("HW2", "12/15", 50);

    manager.getCourse(0).recordAssignmentScore(0, 90);

    manager.getCourse(0).displayAssignments();
    cout << manager.deleteCourse(1) << endl;
    manager.displayCourses();

    cout << manager.getCourseCount() << endl;
    cout << manager.getTotalCredits() << endl;
    cout << manager.deleteCourse(-1) << endl;
    cout << manager.deleteCourse(10) << endl;
    return 0;
}