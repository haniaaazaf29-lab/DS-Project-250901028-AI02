#include "ArrayPriorityQueue.h"

ArrayPriorityQueue::ArrayPriorityQueue()
{
    size=0;
}

void ArrayPriorityQueue::insert(Alert a)
{
    if(size==100000)
        return;

    alerts[size]=a;
    size++;
}

Alert ArrayPriorityQueue::peek()
{
    if(size==0)
        return Alert{};

    int highest=0;

    for(int i=1;i<size;i++)
    {
        if(higherPriority(alerts[i],alerts[highest]))
            highest=i;
    }

    return alerts[highest];
}

Alert ArrayPriorityQueue::remove()
{
    if(size==0)
        return Alert{};

    int highest=0;

    for(int i=1;i<size;i++)
    {
        if(higherPriority(alerts[i],alerts[highest]))
            highest=i;
    }

    Alert temp=alerts[highest];

    alerts[highest]=alerts[size-1];
    size--;

    return temp;
}

int ArrayPriorityQueue::getSize()
{
    return size;
}