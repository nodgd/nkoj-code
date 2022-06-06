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




using namespace std;
typedef long long ll;
const int N=22,M=(1<<20)+5;
int n,m,a[N][M],t[M];ll f[M];
int main()
{
    n = read_int(), m = read_int();
    for(int i=0;i<n;++i)
        for(int j=1;j<=m;++j)
        {
            a[i][j] = read_int();
            if(a[i][j]>=0)t[j]+=1<<i;
        }
    for(int i=0;i<n;++i)
        for(int j=1;j<=m;++j)
            if((1<<i)&t[j])
             f[t[j]]+=a[i][j],f[t[j]^(1<<i)]-=a[i][j];
    for(int i=0;i<n;++i)
        for(int j=0;j<(1<<n);++j)
            if((1<<i)&j)f[j^(1<<i)]+=f[j];
    printf("%lld\n",*max_element(f,f+(1<<n)));
    return 0;
}