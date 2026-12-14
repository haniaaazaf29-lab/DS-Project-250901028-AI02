#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "Alert.h"

struct Node
{
    Alert data;
    Node* next;
};

class LinkedList
{
private:
    Node* head;
    int size;

public:
    LinkedList();
    ~LinkedList();
    void insert(Alert a);
    Alert peek();
    Alert remove();
    int getSize();
};

#endif