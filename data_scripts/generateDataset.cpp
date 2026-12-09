#include<iostream>
#include<fstream>
#include<cstdlib>
#include "../src/Alert.h"
using namespace std;

int main()
{
    ofstream file("data/alerts.csv");

    if(!file)
    {
        cout<<"File could not be created!"<<endl;
        return 1;
    }

    srand(42);

    string types[6]={"Routine Status",
                     "Sensor Error",
                     "Temperature Warning",
                     "Power Warning",
                     "Communication Failure",
                     "Battery Failure"};

    int minimum[6]={1,201,401,601,801,901};
    int maximum[6]={200,400,600,800,900,1000};

    file<<"alertID,satelliteID,alertType,priority,arrivalTime"<<endl;

    Alert a;

    for(int i=1;i<=100000;i++)
    {
        int type=rand()%6;

        a.alertID=i;
        a.satelliteID=rand()%100+1;
        a.alertType=types[type];
        a.priority=minimum[type]+rand()%(maximum[type]-minimum[type]+1);
        a.arrivalTime=i;

        file<<a.alertID<<","<<a.satelliteID<<","
            <<a.alertType<<","<<a.priority<<","
            <<a.arrivalTime<<endl;
    }

    file.close();

    if(!file)
    {
        cout<<"Error writing dataset!"<<endl;
        return 1;
    }

    cout<<"100000 satellite alerts generated successfully!"<<endl;

    return 0;
}