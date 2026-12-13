#ifndef GRADEITEM_H
#define GRADEITEM_H

#include <string>
using namespace std;

class GradeItem {
private:
    string name;
    double weight;
    double grade;

public:
    GradeItem(string name, double weight, double grade);

    string getName() const;
    double getWeight() const;
    double getGrade() const;
    bool isGraded() const;
    bool setGrade(double newGrade);
};

#endif