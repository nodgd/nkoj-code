// By xxx250
//long long ans=2;


#include<iostream>
#include<cstring>
FILE *fp;
const int N=4e5+5;
void xxx(int x){if(!x)puts("0"),exit(0);}
int n,t[N],a[N],cnt;char s[N];
int Abs(int x){return x<0?-x:x;}
int main(){
	xxx((fp=freopen("input.txt","r",stdin))!=NULL);
	scanf("%d",&n);n=n*2;
	for(int i=1;i<=n;i++)scanf("%d",a+i);
	xxx((fp=freopen("output.txt","r",stdin))!=NULL);
	xxx(scanf("%s",s+1)==1);xxx((int)strlen(s+1)==n);
    for(int i=1;i<=n;i++){
        xxx(s[i]=='('||s[i]==')');
        if(s[i]==')')xxx(cnt),ans-=Abs(a[i]-a[t[cnt]]),cnt--;
        else t[++cnt]=i;
    }
    xxx(ans==0);puts("1");return 0;
}
