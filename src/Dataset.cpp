#include<iostream>
#include<fstream>
#include "Dataset.h"
using namespace std;

int loadDataset(string filename,Alert alerts[],int size)
{
    ifstream file(filename);

    if(!file)
    {
        cout<<"File could not be opened!"<<endl;
        return -1;
    }

    string value;
    int count=0;

    getline(file,value);

    while(count<size)
    {
        if(!getline(file,value,','))
            break;

        alerts[count].alertID=stoi(value);

        getline(file,value,',');
        alerts[count].satelliteID=stoi(value);

        getline(file,alerts[count].alertType,',');

        getline(file,value,',');
        alerts[count].priority=stoi(value);

        getline(file,value);
        alerts[count].arrivalTime=stoi(value);

        count++;
    }

    file.close();

    return count;
}