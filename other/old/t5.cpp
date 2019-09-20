#include<iostream>
using namespace std;
long long a[200];
int main(){
	long long n;
	cin>>n;
  for(int i=1;i<=n;i++){
	cin>>a[i];
  	cout<<"4"<<endl;
     if(a[i]%29==0){
     	cout<<a[i]/29<<" "<<a[i]/29*11<<" "<<a[i]/29*19<<" "<<a[i]<<endl;
     }
     else if(a[i]%19==0){
     	cout<<a[i]/19<<" "<<a[i]/19*11<<" "<<a[i]<<" "<<a[i]/19*29<<endl;
     }
     else if(a[i]%11==0){
     	cout<<a[i]/11<<" "<<a[i]/11*5<<" "<<a[i]/11*7<<" "<<a[i]<<endl;
     	cout<<a[i]/11<<" "<<a[i]<<" "<<a[i]/11*19<<" "<<a[i]/11*29<<endl;
     }
     else if(a[i]%7==0){
     	cout<<a[i]/7<<" "<<a[i]/7*5<<" "<<a[i]<<" "<<a[i]/7*11<<endl;
     }
     else if(a[i]%5==0){
     	cout<<a[i]/5<<" "<<a[i]<<" "<<a[i]/5*7<<" "<<a[i]/5*11<<endl;
     }
     cout<<a[i]<<" "<<a[i]*5<<" "<<a[i]*7<<" "<<a[i]*11<<endl;
     cout<<a[i]<<" "<<a[i]*11<<" "<<a[i]*19<<" "<<a[i]*29<<endl;
 } 
}