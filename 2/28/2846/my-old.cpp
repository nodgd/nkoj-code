#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

#include <cstdio>
#include <cstdlib>
using namespace std;
const int maxn=200005,maxm=400005,inf=999999999;
int N;
int x[maxm],y[maxm],z[maxm],nExt[maxm],last[maxn];
int f[maxn][4];
inline void _getnum(int &xx)
{
    xx = read_int();
    // char tt=getchar();
    // while(tt<'0'||tt>'9')tt=getchar();
    // for(xx=0;tt>='0'&&tt<='9';tt=getchar())xx=xx*10+(tt-'0');
}
inline int _max(const int num1,const int num2)
{
    if(num1>num2)return num1;
    else return num2;
}
void _dp(int i,int fa)
{
    int j,v,t,t1,t2,t3;
    for(j=last[i];j>0;j=nExt[j])
        if(y[j]!=fa)_dp(y[j],i);
    
    for(j=last[i];j>0;j=nExt[j])
        if(y[j]!=fa)
        {
            v=y[j];
            t1=_max(f[v][0],f[v][1]+z[j]);
            f[i][0]+=t1;
        }
    
    t=-inf;
    for(j=last[i];j>0;j=nExt[j])
        if(y[j]!=fa)
        {
            v=y[j];
            t1=_max(f[v][0],f[v][1]+z[j]);
            f[i][1]+=t1;
            if(t<f[v][0]+z[j]-t1)t=f[v][0]+z[j]-t1;
        }
    f[i][1]+=t;
    
    t=-inf;
    for(j=last[i];j>0;j=nExt[j])
        if(y[j]!=fa)
        {
            v=y[j];
            t1=_max(f[v][0],f[v][1]+z[j]);
            f[i][2]+=t1;
            if(t<f[v][3]+z[j]-t1)t=f[v][3]+z[j]-t1;
        }
    f[i][2]+=t;
    t=-inf;t2=0;
    for(j=last[i];j>0;j=nExt[j])
        if(y[j]!=fa)
        {
            v=y[j];
            t1=_max(f[v][0],f[v][1]+z[j]);
            t2+=t1;
            if(t<f[v][2]-t1)t=f[v][2]-t1;
        }
    if(f[i][2]<t2+t)f[i][2]=t2+t;
    t=t3=-inf;t2=0;
    for(j=last[i];j>0;j=nExt[j])
        if(y[j]!=fa)
        {
            v=y[j];
            t1=_max(f[v][0],f[v][1]+z[j]);
            t2+=t1;
            if(t<f[v][0]+z[j]-t1+t3)t=f[v][0]+z[j]-t1+t3;
            if(t3<f[v][2]+z[j]-t1)t3=f[v][2]+z[j]-t1;
        }
    if(f[i][2]<t2+t)f[i][2]=t2+t;
    t=t3=-inf;t2=0;
    for(j=last[i];j>0;j=nExt[j])
        if(y[j]!=fa)
        {
            v=y[j];
            t1=_max(f[v][0],f[v][1]+z[j]);
            t2+=t1;
            if(t<f[v][2]+z[j]-t1+t3)t=f[v][2]+z[j]-t1+t3;
            if(t3<f[v][0]+z[j]-t1)t3=f[v][0]+z[j]-t1;
        }
    if(f[i][2]<t2+t)f[i][2]=t2+t;
    if(f[i][2]<f[i][0])f[i][2]=f[i][0];
    
    t=-inf;
    for(j=last[i];j>0;j=nExt[j])
        if(y[j]!=fa)
        {
            v=y[j];
            t1=_max(f[v][0],f[v][1]+z[j]);
            f[i][3]+=t1;
            if(t<f[v][2]+z[j]-t1)t=f[v][2]+z[j]-t1;
        }
    f[i][3]+=t;
    t=-inf;t2=0;
}
int main()
{
    int i,j,k,t;
    _getnum(N);
    for(i=j=1;i<N;i++)
    {
        _getnum(x[j]);_getnum(y[j]);_getnum(z[j]);
        nExt[j]=last[x[j]];last[x[j]]=j;j++;
        x[j]=y[j-1];y[j]=x[j-1];z[j]=z[j-1];
        nExt[j]=last[x[j]];last[x[j]]=j;j++;
    }
    _dp(1,0);
    printf("%d\n",f[1][2]);
    return 0;
}