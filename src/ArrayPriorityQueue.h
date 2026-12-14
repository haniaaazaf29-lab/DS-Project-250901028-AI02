#ifndef ARRAYPRIORITYQUEUE_H
#define ARRAYPRIORITYQUEUE_H

#include "Alert.h"

class ArrayPriorityQueue
{
private:
    Alert alerts[100000];
    int size;

public:
    ArrayPriorityQueue();
    void insert(Alert a);
    Alert peek();
    Alert remove();
    int getSize();
    void clear()
{
    size=0;
}
};

#endif