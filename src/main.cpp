#include<iostream>
#include "ArrayPriorityQueue.h"
#include "LinkedList.h"
#include "AVLTree.h"
#include "Dataset.h"
#include "../benchmarks/Benchmark.h"

using namespace std;

ArrayPriorityQueue arr;
LinkedList listQueue;
AVLTree tree;

Alert alerts[100000];

int choice;

// Insert into selected structure
void insertAlert(Alert a)
{
    if(choice==1)
        arr.insert(a);
    else if(choice==2)
        listQueue.insert(a);
    else
        tree.insert(a);
}

// Find highest priority alert
Alert peekAlert()
{
    if(choice==1)
        return arr.peek();
    else if(choice==2)
        return listQueue.peek();
    else
        return tree.peek();
}

// Remove highest priority alert
Alert removeAlert()
{
    if(choice==1)
        return arr.remove();
    else if(choice==2)
        return listQueue.remove();
    else
        return tree.remove();
}

// Count pending alerts
int getSize()
{
    if(choice==1)
        return arr.getSize();
    else if(choice==2)
        return listQueue.getSize();
    else
        return tree.getSize();
}

// Display alert details
void display(Alert a)
{
    cout<<"Alert ID: "<<a.alertID<<endl;
    cout<<"Satellite ID: "<<a.satelliteID<<endl;
    cout<<"Alert Type: "<<a.alertType<<endl;
    cout<<"Priority: "<<a.priority<<endl;
    cout<<"Arrival Time: "<<a.arrivalTime<<endl;
    cout<<"-----------------------------"<<endl;
}

int main()
{
    int option;
    int dataset;
    int count=0;
    int nextID=1;
    int nextTime=1;

    cout<<"================================"<<endl;
    cout<<"          ASTROSIGNAL           "<<endl;
    cout<<"   Satellite Alert Management   "<<endl;
    cout<<"================================"<<endl;

    cout<<"1. Array Priority Queue"<<endl;
    cout<<"2. Sorted Linked List"<<endl;
    cout<<"3. AVL Tree"<<endl;
    cout<<"4. Run Performance Benchmark"<<endl;
    cout<<"Select data structure: ";
    cin>>choice;

if(choice==4)
{
    runBenchmark();
    return 0;
}

if(choice<1 || choice>3)
{
    cout<<"Invalid choice"<<endl;
    return 0;
}

    cout<<endl;
    cout<<"1. Load Sample Dataset"<<endl;
    cout<<"2. Load Full Dataset"<<endl;
    cout<<"3. Start Empty"<<endl;
    cout<<"Enter choice: ";
    cin>>dataset;

    if(dataset==1)
    {
        count=loadDataset("data/sample_alerts.csv",
                          alerts,100000);
    }
    else if(dataset==2)
    {
        count=loadDataset("data/alerts.csv",
                          alerts,100000);
    }
    else if(dataset!=3)
    {
        cout<<"Invalid choice"<<endl;
        return 0;
    }

    if(count==-1)
    {
        cout<<"Unable to load dataset"<<endl;
        return 1;
    }

    // Insert dataset into selected structure
    for(int i=0;i<count;i++)
    {
        insertAlert(alerts[i]);

        if(alerts[i].alertID>=nextID)
            nextID=alerts[i].alertID+1;

        if(alerts[i].arrivalTime>=nextTime)
            nextTime=alerts[i].arrivalTime+1;
    }

    cout<<"Total alerts loaded: "<<count<<endl;

    do
    {
        cout<<endl;
        cout<<"========== MAIN MENU =========="<<endl;
        cout<<"1. Insert New Alert"<<endl;
        cout<<"2. View Highest Priority Alert"<<endl;
        cout<<"3. Process Highest Priority Alert"<<endl;
        cout<<"4. View Pending Alert Count"<<endl;
        cout<<"5. Exit"<<endl;
        cout<<"Enter choice: ";

        if(!(cin>>option))
        {
            cout<<"Invalid input"<<endl;
            return 0;
        }

        if(option==1)
        {
            if(getSize()==100000)
            {
                cout<<"Queue is full"<<endl;
                continue;
            }

            Alert a;

            cout<<"Enter Satellite ID: ";
            if(!(cin>>a.satelliteID))
                return 0;

            cout<<"Enter Alert Type: ";
            getline(cin>>ws,a.alertType);

            cout<<"Enter Priority (1-1000): ";
            if(!(cin>>a.priority))
                return 0;

            if(a.priority<1 || a.priority>1000)
            {
                cout<<"Invalid priority"<<endl;
                continue;
            }

            a.alertID=nextID;
            a.arrivalTime=nextTime;

            nextID++;
            nextTime++;

            insertAlert(a);

            cout<<"Alert inserted successfully"<<endl;
        }

        else if(option==2)
        {
            if(getSize()==0)
                cout<<"No pending alerts"<<endl;
            else
            {
                cout<<"Highest Priority Alert"<<endl;
                display(peekAlert());
            }
        }

        else if(option==3)
        {
            if(getSize()==0)
                cout<<"No pending alerts"<<endl;
            else
            {
                cout<<"Processing Alert"<<endl;
                display(removeAlert());
            }
        }

        else if(option==4)
        {
            cout<<"Pending Alerts: "<<getSize()<<endl;
        }

        else if(option==5)
        {
            cout<<"Exiting AstroSignal..."<<endl;
        }

        else
        {
            cout<<"Invalid choice"<<endl;
        }

    }while(option!=5);

    return 0;
}