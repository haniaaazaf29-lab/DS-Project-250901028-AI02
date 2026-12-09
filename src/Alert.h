#ifndef ALERT_H
#define ALERT_H

#include<string>
using namespace std;

struct Alert
{
    int alertID;
    int satelliteID;
    string alertType;
    int priority;
    int arrivalTime;
};
inline int higherPriority(const Alert &a,const Alert &b)
{
    if(a.priority>b.priority)
        return 1;
    else if(a.priority<b.priority)
        return 0;

    else if(a.arrivalTime<b.arrivalTime)
        return 1;
    else if(a.arrivalTime>b.arrivalTime)
        return 0;

    else if(a.alertID<b.alertID)
        return 1;
    else
        return 0;
}
#endif