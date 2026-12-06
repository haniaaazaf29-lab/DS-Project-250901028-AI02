#include<iostream>
#include "../src/Alert.h"
using namespace std;

int main()
{
    Alert a={1,25,"Battery Failure",950,20};
    Alert b={2,30,"Sensor Error",500,10};

    if(higherPriority(a,b)==1)
        cout<<a.alertType<<" will be processed first"<<endl;
    else
        cout<<b.alertType<<" will be processed first"<<endl;

    return 0;
}