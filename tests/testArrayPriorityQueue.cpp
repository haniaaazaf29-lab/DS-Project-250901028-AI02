#include<iostream>
#include "../src/ArrayPriorityQueue.h"
using namespace std;

int main()
{
    static ArrayPriorityQueue q;

    q.insert({1,25,"Battery Failure",950,20});
    q.insert({2,30,"Sensor Error",500,10});
    q.insert({3,15,"Signal Loss",800,15});
    q.insert({4,40,"Overheating",950,5});

    cout<<"Total alerts: "<<q.getSize()<<endl;

    cout<<"Highest priority: "<<q.peek().alertType<<endl;

    while(q.getSize()>0)
    {
        Alert a=q.remove();

        cout<<"Processed: "<<a.alertType<<endl;
    }

    cout<<"Remaining alerts: "<<q.getSize()<<endl;

    return 0;
}