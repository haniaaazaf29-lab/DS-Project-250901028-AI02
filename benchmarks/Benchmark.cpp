#include<iostream>
#include<fstream>
#include<chrono>
#include "Benchmark.h"
#include "../src/Dataset.h"
#include "../src/ArrayPriorityQueue.h"
#include "../src/LinkedList.h"
#include "../src/AVLTree.h"

using namespace std;
using namespace chrono;

// Variables already defined in main.cpp
extern int choice;
extern Alert alerts[100000];
extern ArrayPriorityQueue arr;

// Functions already defined in main.cpp
void insertAlert(Alert a);
Alert removeAlert();
Alert peekAlert();
int getSize();

// Calculate time in milliseconds
double getTime()
{
    return duration<double,milli>(
        steady_clock::now().time_since_epoch()
    ).count();
}

// Calculate estimated memory
double calculateMemory(int choice,int n)
{
    double memory=0;

    if(choice==1)
    {
        memory=sizeof(ArrayPriorityQueue);
    }
    else if(choice==2)
    {
        memory=sizeof(LinkedList)+n*sizeof(Node);
    }
    else if(choice==3)
    {
        memory=sizeof(AVLTree)+n*sizeof(AVLNode);
    }

    return memory/1024.0;
}

// Test selected data structure
Result testStructure(Alert alerts[],int n)
{
    Result r={};

    double start,end;

    // Calculate loading time
    start=getTime();

    for(int i=0;i<n;i++)
    {
        insertAlert(alerts[i]);
    }

    end=getTime();

    r.loadingTime=end-start;

    int index=0;

    // Perform 10000 mixed operations
    for(int i=0;i<10;i++)
    {
        // Remove 400 alerts
        start=getTime();

        for(int j=0;j<400;j++)
        {
            removeAlert();
        }

        end=getTime();

        r.removalTime+=end-start;

        // Insert 400 alerts
        start=getTime();

        for(int j=0;j<400;j++)
        {
            Alert a=alerts[index];

            a.alertID=100001+index;
            a.arrivalTime=100001+index;

            insertAlert(a);

            index++;
        }

        end=getTime();

        r.insertionTime+=end-start;

        // View highest priority 200 times
        start=getTime();

        for(int j=0;j<200;j++)
        {
            peekAlert();
        }

        end=getTime();

        r.peekTime+=end-start;
    }

    // Calculate total operation time
    r.totalTime=r.insertionTime+
                r.removalTime+
                r.peekTime;

    return r;
}

// Empty structure before next experiment
void clearStructure()
{
    if(choice==1)
    {
        arr.clear();
    }
    else
    {
        while(getSize()>0)
        {
            removeAlert();
        }
    }
}

// Run all experiments
void runBenchmark()
{
    int sizes[4]={10000,25000,50000,100000};

    string names[3]={"Array","Linked List","AVL Tree"};

    // Load complete dataset
    int count=loadDataset("data/alerts.csv",
                          alerts,100000);

    if(count<100000)
    {
        cout<<"Dataset missing or incomplete"<<endl;
        return;
    }

    // Create results file
    ofstream file("benchmarks/results.csv");

    if(!file)
    {
        cout<<"Unable to create results file"<<endl;
        return;
    }

    // Write column headings
    file<<"Structure,Dataset Size,Loading Time,"
        <<"Insertion Time,Removal Time,Peek Time,"
        <<"Total Time,Estimated Memory KiB"<<endl;

    cout<<"================================"<<endl;
    cout<<"      ASTROSIGNAL BENCHMARK     "<<endl;
    cout<<"================================"<<endl;

    // Select data structure
    for(int i=0;i<3;i++)
    {
        choice=i+1;

        clearStructure();

        // Select dataset size
        for(int j=0;j<4;j++)
        {
            int n=sizes[j];

            cout<<endl;
            cout<<"Testing: "<<names[i]<<endl;
            cout<<"Dataset Size: "<<n<<endl;

            // Perform benchmark
            Result r=testStructure(alerts,n);

            // Check remaining alert count
            if(getSize()!=n)
            {
                cout<<"Incorrect alert count"<<endl;
                return;
            }

            // Calculate memory
            r.memory=calculateMemory(choice,n);

            // Display results
            cout<<"Loading Time: "
                <<r.loadingTime<<" ms"<<endl;

            cout<<"Insertion Time: "
                <<r.insertionTime<<" ms"<<endl;

            cout<<"Removal Time: "
                <<r.removalTime<<" ms"<<endl;

            cout<<"Peek Time: "
                <<r.peekTime<<" ms"<<endl;

            cout<<"Total Time: "
                <<r.totalTime<<" ms"<<endl;

            cout<<"Estimated Memory: "
                <<r.memory<<" KiB"<<endl;

            cout<<"-----------------------------"<<endl;

            // Save results in CSV file
            file<<names[i]<<","
                <<n<<","
                <<r.loadingTime<<","
                <<r.insertionTime<<","
                <<r.removalTime<<","
                <<r.peekTime<<","
                <<r.totalTime<<","
                <<r.memory<<endl;

            // Empty structure
            clearStructure();
        }
    }

    file.close();

    if(!file)
    {
        cout<<"Error saving results"<<endl;
        return;
    }

    cout<<endl;
    cout<<"Benchmark completed successfully"<<endl;
    cout<<"Results saved in benchmarks/results.csv"<<endl;
}