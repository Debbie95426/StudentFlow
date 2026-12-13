#include "gradeitem.h"

GradeItem::GradeItem(string name, double weight, double grade) {
    this->name = name;
    this->weight = weight;
    this->grade = grade;
}

string GradeItem::getName() const {
    return name;
}

double GradeItem::getWeight() const {
    return weight;
}

double GradeItem::getGrade() const {
    return grade;
}

bool GradeItem::isGraded() const {
    return grade != -1;
}

bool GradeItem::setGrade(double newGrade) {
    if (!(newGrade >= 0 && newGrade <= 100)) {
        return false;
    }

    grade = newGrade;
    return true;
}