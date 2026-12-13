#include "targetgradecalculator.h"
#include <iostream>
#include <iomanip>
#include <cmath>
#include <limits>

using namespace std;

bool TargetGradeCalculator::setTargetGrade(double target) {
    if (!(target >= 0 && target <= 100)) {
        return false;
    }

    targetGrade = target;
    return true;
}

bool TargetGradeCalculator::addGradeItem(
    string name, double weight, double grade
) {
    if (!(weight > 0 && weight <= 100)) {
        return false;
    }

    if (grade != -1 && !(grade >= 0 && grade <= 100)) {
        return false;
    }

    GradeItem newItem(name, weight, grade);
    gradeItems.push_back(newItem);

    return true;
}

bool TargetGradeCalculator::validateWeights() const {
    double totalWeight = 0;

    for (int i = 0; i < gradeItems.size(); i++) {
        totalWeight += gradeItems[i].getWeight();
    }

    return abs(totalWeight - 100) < 0.000001;
}

double TargetGradeCalculator::calculateRequiredGrade() const {
    double earnedGrade = 0;
    double remainingWeight = 0;

    if (!validateWeights()) {
        return numeric_limits<double>::quiet_NaN();
    }

    for (int i = 0; i < gradeItems.size(); i++) {
        double weight = gradeItems[i].getWeight() / 100.0;

        if (gradeItems[i].isGraded()) {
            earnedGrade += gradeItems[i].getGrade() * weight;
        } else {
            remainingWeight += weight;
        }
    }

    if (remainingWeight == 0) {
        if (earnedGrade >= targetGrade) {
            return 0;
        }

        return numeric_limits<double>::infinity();
    }

    return (targetGrade - earnedGrade) / remainingWeight;
}

double TargetGradeCalculator::calculateSpecificGrade(
    int index, vector<double> estimatedGrades
) const {
    if (!validateWeights() ||
        index < 0 || index >= gradeItems.size() ||
        estimatedGrades.size() != gradeItems.size()) {
        return numeric_limits<double>::quiet_NaN();
    }

    if (gradeItems[index].isGraded()) {
        return numeric_limits<double>::quiet_NaN();
    }

    double earnedGrade = 0;

    for (int i = 0; i < gradeItems.size(); i++) {
        if (i == index) {
            continue;
        }

        GradeItem item = gradeItems[i];

        if (!item.isGraded()) {
            if (!item.setGrade(estimatedGrades[i])) {
                return numeric_limits<double>::quiet_NaN();
            }
        }

        earnedGrade += item.getGrade() *
                       item.getWeight() / 100.0;
    }

    double selectedWeight =
        gradeItems[index].getWeight() / 100.0;

    return (targetGrade - earnedGrade) / selectedWeight;
}

void TargetGradeCalculator::displayGradeItems() const {
    cout << "\n===== Grade Items =====" << endl;

    for (int i = 0; i < gradeItems.size(); i++) {
        cout << i + 1 << ". "
             << gradeItems[i].getName() << " | "
             << gradeItems[i].getWeight() << "% | ";

        if (gradeItems[i].isGraded()) {
            cout << gradeItems[i].getGrade() << "%";
        } else {
            cout << "Not graded";
        }

        cout << endl;
    }
}

void TargetGradeCalculator::displayResult(
    double requiredGrade
) const {
    cout << "\n===== Result =====" << endl;
    cout << fixed << setprecision(2);
    cout << "Target grade: " << targetGrade << "%" << endl;

    if (isnan(requiredGrade)) {
        cout << "Invalid grading information." << endl;
    } else if (isinf(requiredGrade)) {
        cout << "No remaining grade items." << endl;
        cout << "Target grade is not achievable." << endl;
    } else if (requiredGrade <= 0) {
        cout << "Required grade: 0.00%" << endl;
        cout << "Target grade is already secured!" << endl;
    } else {
        cout << "Required grade: "
             << requiredGrade << "%" << endl;

        if (requiredGrade > 100) {
            cout << "Target grade is not achievable." << endl;
        } else {
            cout << "Target grade is achievable!" << endl;
        }
    }

    cout << defaultfloat << setprecision(6);
}