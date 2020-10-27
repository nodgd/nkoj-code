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
const int P=1000000007;
int N,M,K;
int h[755][755],f[755][755];
int S,s[500005];
inline void _getnum(int &xx)
{
    xx = read_int();
    // char tt=getchar();
    // while(tt<'0'||tt>'9')tt=getchar();
    // for(xx=0;tt>='0'&&tt<='9';tt=getchar())xx=xx*10+(tt-'0');
}
void _solve(int yl,int yr)
{
    int my,i,j,k,*t;
    if(yl==yr)return;
    my=(yl+yr)>>1;
    _solve(yl,my);
    for(i=1;i<N;)
    {
        for(j=yl;j<=my;j++)
        {
            t=&s[h[i][j]];
            *t+=k=f[i][j];
            if(*t>=P)*t-=P;
            S+=k;
            if(S>=P)S-=P;
        }
        i++;
        for(;j<=yr;j++)
        {
            t=&f[i][j];
            *t+=S-s[h[i][j]];
            if(*t>=P)*t-=P;
            if(*t<0)*t+=P;
        }
    }
    for(i=1;i<N;i++)
        for(j=yl;j<=yr;j++)
            s[h[i][j]]=0;
    S=0;
    _solve(my+1,yr);
}
int main()
{
    int i,j,k,t;
    _getnum(N);_getnum(M);_getnum(K);
    f[1][1]=1;
    for(i=1;i<=N;i++)
        for(j=1;j<=M;j++)
            _getnum(h[i][j]);
    _solve(1,M);
    printf("%d\n",f[N][M]);
    return 0;
}
