#include "classschedule.h"
#include <iostream>
#include <string>
using namespace std;
ClassSchedule::ClassSchedule(int classDay, int begin, int end, string location){
    classDay = day;
    begin = startTime;
    end = endTime;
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
    return location;
}

bool ClassSchedule::updateDay(int newDay){
    day = newDay;
    return true;
}

bool ClassSchedule:: updateTime(int newBegin, int newEnd){
    startTime = newBegin;
    endTime = newEnd;
    return true; 
}

void ClassSchedule::updateLocation(string newLocation){
    position = newLocation;
}