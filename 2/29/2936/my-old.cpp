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
const int maxn=20005,maxm=50005;
const int maxq=50005,inf=999999999;
int N,M,Q;
int fath[maxn],size[maxn],Zi[maxn],Zj[maxn],top;
int ex[maxm],ey[maxm],ez[maxm];
int vp[maxm<<2],totp,F[maxm];
int qk[maxq],qz[maxq];
long long S,qans[maxq];
inline void _getnum(int &xx)
{
    // char tt=getchar();
    // while(tt<'0'||tt>'9')tt=getchar();
    // for(xx=0;tt>='0'&&tt<='9';tt=getchar())xx=xx*10+(tt-'0');
    xx = read_int();
}
char o[35];
inline void _putnum(long long xx)
{
    // if(xx==0){putchar('0');return;}
    // int i;
    // for(i=0;xx!=0;i++,xx/=10)o[i]=xx%10+'0';
    // for(i--;i>=0;i--)putchar(o[i]);
    printf("%lld", xx);
}
int _getfath(int i)
{
    while(fath[i]!=i)i=fath[i];
    return i;
}
inline void _merge(int i,int j)
{
    int t;
    if(size[i]<size[j])t=i,i=j,j=t;
    fath[j]=i;size[i]+=size[j];
    Zi[top]=i;Zj[top++]=j;
}
void _qst(int l,int r,int *pp)
{
    int i,j,m,t;
    i=l;j=r;
    m=pp[(i+j)>>1];
    while(i<=j)
    {
        while(ez[pp[i]]<ez[m])i++;
        while(ez[pp[j]]>ez[m])j--;
        if(i<=j)
        {
            t=pp[i];pp[i]=pp[j];pp[j]=t;
            i++;j--;
        }
    }
    if(i<r)_qst(i,r,pp);
    if(l<j)_qst(l,j,pp);
}
void _back_to(int t)
{
    int u,v;
    while(top>t)
    {
        u=Zi[--top];v=Zj[top];
        fath[v]=v;size[u]-=size[v];
    }
}
void _solve(int L,int R,int *p0,int e0)
{
    int i,j,k,t,tim,u,v,mid,e,te,*p;
    long long dS;
    if(L==R)
    {
        i=L;
        ez[qk[i]]=qz[i];
        t=ez[qk[i]];
        if(e0>=1&&t>ez[p0[1]])t=ez[p0[1]];
        qans[i]=S+t;
        return;
    }
    mid=(L+R)>>1;
    tim=(L+R)|(L!=R);
    t=top;
    
    //?????? 
    for(i=L;i<=mid;i++)
    {
        j=qk[i];F[j]=tim;
        u=_getfath(ex[j]);
        v=_getfath(ey[j]);
        if(u==v)continue;
        _merge(u,v);
    }
    p=vp+totp;e=0;
    for(i=mid+1;i<=R;i++)
        if(F[qk[i]]!=tim)
            F[p[++e]=qk[i]]=0;
    for(i=1;i<=e0;i++)
        if(F[p0[i]]!=tim)
            F[p[++e]=p0[i]]=0;
    _qst(1,e,p);
    dS=0;
    for(i=1;i<=e;i++)
    {
        j=p[i];
        u=_getfath(ex[j]);
        v=_getfath(ey[j]);
        if(u==v)continue;
        _merge(u,v);
        dS+=ez[j];F[j]=-tim;
    }
    _back_to(t);
    for(i=1;i<=e;i++)
    {
        j=p[i];
        if(F[j]!=-tim)continue;
        u=_getfath(ex[j]);
        v=_getfath(ey[j]);
        if(u==v)continue;
        _merge(u,v);
    }
    //???????? 
    k=top;
    for(i=1,te=0;i<=e;i++)
    {
        j=p[i];
        if(F[j]==-tim)continue;
        u=_getfath(ex[j]);
        v=_getfath(ey[j]);
        if(u==v)continue;
        _merge(u,v);
        p[++te]=p[i];
    }
    for(i=L;i<=mid;i++)F[qk[i]]=0;
    S+=dS;
    totp+=te+1;
    _back_to(k);
    _solve(L,mid,p,te);
    totp-=te+1;
    _back_to(t);
    S-=dS;
    
    //?????? 
    for(i=mid+1;i<=R;i++)
    {
        j=qk[i];F[j]=tim;
        u=_getfath(ex[j]);
        v=_getfath(ey[j]);
        if(u==v)continue;
        _merge(u,v);
    }
    p=vp+totp;e=0;
    for(i=L;i<=mid;i++)
        if(F[qk[i]]!=tim)
            F[p[++e]=qk[i]]=0;
    for(i=1;i<=e0;i++)
        if(F[p0[i]]!=tim)
            F[p[++e]=p0[i]]=0;
    _qst(1,e,p);
    dS=0;
    for(i=1;i<=e;i++)
    {
        j=p[i];
        u=_getfath(ex[j]);
        v=_getfath(ey[j]);
        if(u==v)continue;
        _merge(u,v);
        dS+=ez[j];F[j]=-tim;
    }
    _back_to(t);
    for(i=1;i<=e;i++)
    {
        j=p[i];
        if(F[j]!=-tim)continue;
        u=_getfath(ex[j]);
        v=_getfath(ey[j]);
        if(u==v)continue;
        _merge(u,v);
    }
    //???????? 
    k=top;
    for(i=1,te=0;i<=e;i++)
    {
        j=p[i];
        if(F[j]==-tim)continue;
        u=_getfath(ex[j]);
        v=_getfath(ey[j]);
        if(u==v)continue;
        _merge(u,v);
        p[++te]=p[i];
    }
    S+=dS;
    totp+=te+1;
    _back_to(k);
    _solve(mid+1,R,p,te);
    totp-=te+1;
    _back_to(t);
    S-=dS;
}
int main()
{
    int i,j,k,u,v,e,te,*p;
    _getnum(N);_getnum(M);_getnum(Q);
    for(i=1;i<=M;i++)
    {
        _getnum(ex[i]);
        _getnum(ey[i]);
        _getnum(ez[i]);
    }
    for(i=1;i<=Q;i++)
    {
        _getnum(qk[i]);
        _getnum(qz[i]);
    }
    for(i=1;i<=N;i++)
    {
        fath[i]=i;
        size[i]=1;
    }
    
    //?????? 
    for(i=1;i<=Q;i++)
    {
        j=qk[i];F[j]=-1;
        u=_getfath(ex[j]);
        v=_getfath(ey[j]);
        if(u==v)continue;
        _merge(u,v);
    }
    p=vp+totp;e=0;
    for(i=1;i<=M;i++)if(F[i]!=-1)p[++e]=i;
    _qst(1,e,p);
    for(i=1;i<=e;i++)
    {
        j=p[i];
        u=_getfath(ex[j]);
        v=_getfath(ey[j]);
        if(u==v)continue;
        _merge(u,v);
        F[j]=1;S+=ez[j];
    }
    _back_to(0);
    for(i=1;i<=e;i++)
    {
        j=p[i];
        if(F[j]!=1)continue;
        u=_getfath(ex[j]);
        v=_getfath(ey[j]);
        _merge(u,v);
    }
    //???????? 
    k=top;
    for(i=1,te=0;i<=e;i++)
    {
        j=p[i];
        if(F[j]==-1)continue;
        u=_getfath(ex[j]);
        v=_getfath(ey[j]);
        if(u==v)continue;
        _merge(u,v);
        p[++te]=j;
    }
    totp+=te+1;
    _back_to(k);
    _solve(1,Q,p,te);
    for(i=1;i<=Q;i++)
        _putnum(qans[i]),putchar('\n');
    return 0;
}