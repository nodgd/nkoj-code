#include<bits/stdc++.h>
using namespace std;
 
int main()
{
    int x,y;
    cin>>x>>y;
    if((x==0 || x == 1) && y==0)
        cout<<0;
    else if( x<0 && (abs(x) > y  && ( y>=x ) ))
        cout<<x*(-1)*4 -1;
    else if( x> 0 && ((x >= y) && (y > (x-1)*(-1))))
        cout<< (x-1)*4+1;
    else if( y > 0)
        cout<<y*4-2;
    else if(  y<0)
        cout<<abs(y*4);
}