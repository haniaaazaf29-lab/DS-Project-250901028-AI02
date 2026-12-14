#include "LinkedList.h"

LinkedList::LinkedList()
{
    head=nullptr;
    size=0;
}

void LinkedList::insert(Alert a)
{
    Node* n=new Node;
    n->data=a;
    n->next=nullptr;

    if(head==nullptr || higherPriority(a,head->data))
    {
        n->next=head;
        head=n;
    }
    else
    {
        Node* temp=head;

        while(temp->next!=nullptr &&
              higherPriority(temp->next->data,a))
        {
            temp=temp->next;
        }

        n->next=temp->next;
        temp->next=n;
    }

    size++;
}

Alert LinkedList::peek()
{
    if(head==nullptr)
        return Alert{};

    return head->data;
}

Alert LinkedList::remove()
{
    if(head==nullptr)
        return Alert{};

    Node* temp=head;
    Alert a=head->data;

    head=head->next;
    delete temp;
    size--;

    return a;
}

int LinkedList::getSize()
{
    return size;
}

LinkedList::~LinkedList()
{
    while(head!=nullptr)
    {
        Node* temp=head;
        head=head->next;
        delete temp;
    }
}