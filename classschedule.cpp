#include "classschedule.h"
#include <iostream>
#include <string>
using namespace std;
ClassSchedule::ClassSchedule(int classDay, int begin, int end, string location) {
    day = classDay;
    startTime = begin;
    endTime = end;
    position = location;
}

int ClassSchedule::getDay(){
    return day;
}

int ClassSchedule::getStartTime(){
    return startTime;
}

int ClassSchedule::getEndTime(){
    return endTime;
}

string ClassSchedule::getLocation(){
    return position;
}

bool ClassSchedule::updateDay(int newDay) {
    if (newDay < 1 || newDay > 7) {
        return false;
    }
    day = newDay;
    return true;
}

bool ClassSchedule::updateTime(int newBegin, int newEnd) {
    if (newBegin < 0 || newEnd > 1439 || newBegin >= newEnd) {
        return false;
    }
    startTime = newBegin;
    endTime = newEnd;
    return true;
}

void ClassSchedule::updateLocation(string newLocation){
    position = newLocation;
}