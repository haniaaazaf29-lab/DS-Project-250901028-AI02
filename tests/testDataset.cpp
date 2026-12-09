#include<iostream>
#include "../src/Dataset.h"
using namespace std;

int main()
{
    static Alert alerts[100000];

    int count=loadDataset("data/alerts.csv",alerts,100000);

    if(count==-1)
        return 1;

    cout<<"Total alerts loaded: "<<count<<endl;
    cout<<endl;

    for(int i=0;i<5&&i<count;i++)
    {
        cout<<"Alert ID: "<<alerts[i].alertID<<endl;
        cout<<"Satellite ID: "<<alerts[i].satelliteID<<endl;
        cout<<"Alert Type: "<<alerts[i].alertType<<endl;
        cout<<"Priority: "<<alerts[i].priority<<endl;
        cout<<"Arrival Time: "<<alerts[i].arrivalTime<<endl;
        cout<<"-------------------------"<<endl;
    }

    return 0;
}