#ifndef TARGETGRADECALCULATOR_H
#define TARGETGRADECALCULATOR_H

#include <vector>
#include "gradeitem.h"

class TargetGradeCalculator {
private:
    double targetGrade = 0;
    vector<GradeItem> gradeItems;

public:
    bool setTargetGrade(double target);
    bool addGradeItem(string name, double weight, double grade);
    bool validateWeights() const;

    double calculateRequiredGrade() const;

    double calculateSpecificGrade(
        int index,
        vector<double> estimatedGrades
    ) const;

    void displayGradeItems() const;
    void displayResult(double requiredGrade) const;
};

#endif