#include<cstdio>
#include<iostream>
#include<algorithm>
#include <cstring>
#include <string.h>
#include <cmath>
#include <math.h>
#define ll long long
#define N 1003
#define db double
#define P putchar
#define G getchar
#define mo 23332333
using namespace std;
char ch;
void read(int &n)
{
    n=0;
    ch=G();
    while((ch<'0' || ch>'9') && ch!='-')ch=G();
    int w=1;
    if(ch=='-')w=-1,ch=G();
    while('0'<=ch && ch<='9')n=n*10+ch-'0',ch=G();
    n*=w;
}
void write(int x)
{
     if(x>9) write(x/10);
     P(x%10+'0');
}
int f[2][N*10],w,a[N],b[N],c[N],l,r,d[N*10],ti[N*10];
int T,n,p;
int main()
{
    read(T);
    while(T--)
    {
        read(n);read(p);
        for(int i=1;i<=n;i++)
            read(a[i]);
        for(int i=1;i<=n;i++)
            read(b[i]);
        for(int i=1;i<=n;i++)
            read(c[i]);

        memset(f[w],127,sizeof(f[w]));f[w][0]=0;
        for(int i=1;i<=n;i++)
        {
            w=1-w;
            memcpy(f[w],f[1-w],sizeof(f[w]));
            l=1;r=0;
            for(int j=a[i];j<=p;j++)
            {
                /*for(int k=max(0,j-b[i]);k<=j-a[i];k++)
                    f[w][j]=min(f[w][j],f[1-w][k]+c[i]);*/
                while(l<=r && d[r]>=f[1-w][j-a[i]])r--;
                d[++r]=f[1-w][j-a[i]];ti[r]=j-a[i];
                while(ti[l]<j-b[i])l++;
                f[w][j]=min(f[w][j],d[l]+c[i]);
            }
        }
        if(f[w][p]>1000000000)P('I'),P('M'),P('P'),P('O'),P('S'),P('S'),P('I'),P('B'),P('L'),P('E'),P('!'),P('!'),P('!');
            else write(f[w][p]);
        P('\n');
    }
}