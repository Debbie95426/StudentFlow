#ifndef CLASSSCHEDULE_H
#define CLASSSCHEDULE_H
#include <string>

class ClassSchedule{
private:
    int day;
    int startTime;
    int endTime;
    std::string position;

public:
    ClassSchedule(int classDay, int begin, int end, std::string location);
    int getDay();
    int getStartTime();
    int getEndTime();
    std::string getLocation();
    bool updateDay(int newDay);
    bool updateTime(int newBegin, int newEnd);
    void updateLocation(std::string newLocation);

};
#endif