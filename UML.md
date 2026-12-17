```mermaid
classDiagram
    class Task{
        -string taskName
        -string dueDate
        -bool completed

        +Task(string newName, string newDueDate)
        +markComplete() void
        +isCompleted() bool
        +changeDueDate(string newDueDate) void
        +getTaskName() string
        +getDueDate() string
    }
    class ToDoList{
        -vector~Task~ tasks
        +addTask(string taskName, string dueDate) void
        +displayTasks() void
        +deleteTask(int index) bool
        +completeTask(int index) bool
        +updateTaskDueDate(int index, string newDate) bool
    }
    class Assignment{
        -string assignmentName
        -string dueDate
        -double realScore
        -double fullScore
        -bool completed
        
        +Assignment(string name, string date, double perfectScore)
        +getAssignmentName() string
        +getDueDate() string
        +updateDueDate(string newDueDate) void
        +enterRealScore(double newScore) bool
        +getRealScore() double
        +getFullScore() double
        +markComplete() void
        +isCompleted() bool
    }
    class Course{
        -string courseName
        -string courseNumber
        -int credit
        -double score
        -vector~Assignment~ assignments

        +Course(string name, string number, int courseCredit)
        +getCourseName() string
        +getCourseNumber() string
        +getCredit() int
        +getScore() double
        +updateScore(double newScore) void
        +addAssignment(string name, string date, double perfectScore) void
        +displayAssignments() void
        +deleteAssignment(int index) bool
        +completeAssignment(int index) bool 
        +updateAssignmentDueDate(int index, string newDate) bool
        +recordAssignmentScore(int index, double score) bool
    }
    class CourseManager{
        -vector~Course~ courses
        
        +addCourse(string name, string number, int courseCredit) void
        +displayCourses() void
        +deleteCourse(int index) bool
        +getCourse(int index) Course&
        +getCourseCount() int
        +getTotalCredits() int
        +displayUpcomingDeadlines() void
    }
    class ClassSchedule{
        -int day
        -int startTime
        -int endTime
        -string location

        +ClassSchedule(int classDay, int begin, string location)
        +getDay() int
        +getStartTime() int
        +getEndTime() int
        +getLocation() string
        +updateDay(int newDay) bool
        +updateTime(int newBegin, int newEnd) bool
        +updateLocatoin(string newLocation) void
        -vector~ClassSchedule~ schedules
        +addSchedule(int day, int begin, int end, string location) bool
        +displaySchedules() void
        +deleteSchedule(int index) bool
        +updateScheduleDay(int index, int newDay) bool
        +updateScheduleTime(int index, int newBegin, int newEnd) bool
        +updateScheduleLocation(int index, string newLocation) bool
        +getAssignmentCount() int
        +getAssignment(int index) Assignment&
    }
    class GradeItem {
    -string name
    -double weight
    -double grade

    +GradeItem(string name, double weight, double grade)
    +getName() string
    +getWeight() double
    +getGrade() double
    +isGraded() bool
    +setGrade(double newGrade) bool
}

    class TargetGradeCalculator {
    -double targetGrade
    -vector~GradeItem~ gradeItems

    +setTargetGrade(double target) bool
    +addGradeItem(string name, double weight, double grade) bool
    +validateWeights() bool
    +calculateRequiredGrade() double
    +calculateSpecificGrade(int index, vector~double~ estimatedGrades) double
    +displayGradeItems() void
    +displayResult(double requiredGrade) void
}

    TargetGradeCalculator "1" *-- "0..*" GradeItem
    
    ToDoList "1" *-- "0..*" Task
    Course "1" *-- "0..*" Assignment
    CourseManager "1" *-- "0..*" Course
    Course "1" *-- "0..*" ClassSchedule
