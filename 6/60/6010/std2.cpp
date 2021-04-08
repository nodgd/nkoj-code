#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
const int N=1e6;
struct Q{int a,b,c;}q[N];
int A,B,C,pf[N],pg[N],dphi[N],fac[N],fi[N],g[N],gi[N],f[N],mu[N],phi[N],pphi[N],iphi[N],sphi[N],smu[N],inv[N],T,mod,p[N],prime[N],cnt,s1,s2,s3,ffac[N],gd[3005][3005],sgd[3005][3005],sgi[3005][3005];
int qpower(int a,int b)
{
    if(a==1)return 1;int ans=1;if(b<0)b+=mod-1;
    for(;b;b>>=1,a=1ll*a*a%mod)if(b&1)ans=1ll*ans*a%mod;
    return ans;
}
void make(int n)
{
    inv[1]=fac[1]=g[1]=gi[1]=gi[0]=fi[0]=pphi[0]=iphi[0]=mu[1]=phi[1]=ffac[1]=pf[1]=pg[1]=1;
    for(int i=2;i<=n;i++)
    {
        inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
        fac[i]=1ll*fac[i-1]*i%mod,ffac[i]=1ll*ffac[i-1]*qpower(i,i)%mod;
        if(!p[i])prime[++cnt]=i,mu[i]=-1,phi[i]=i-1;
        for(int j=1;j<=cnt&&i*prime[j]<=n;j++)
        {
            int x=i*prime[j];p[x]=1;
            if(i%prime[j])mu[x]=-mu[i],phi[x]=phi[i]*(prime[j]-1);
            else{mu[x]=0,phi[x]=phi[i]*prime[j];break;}
        }
    }
    for(int i=1;i<=n;i++)
        f[i]=i,fi[i]=inv[i],sphi[i]=(sphi[i-1]+phi[i])%(mod-1),smu[i]=(smu[i-1]+mu[i]),
        dphi[i]=qpower(i,phi[i]),pphi[i]=1ll*pphi[i-1]*dphi[i]%mod,iphi[i]=1ll*iphi[i-1]*qpower(inv[i],phi[i])%mod;
    for(int i=1;i<=cnt;i++)
        for(int t=n/prime[i],j=t*prime[i];t;j-=prime[i],t--)
            f[j]=1ll*f[j]*fi[t]%mod,
            fi[j]=1ll*fi[j]*f[t]%mod;
    for(int i=2;i<=n;i++)
        pg[i]=qpower(f[i],1ll*i*i%(mod-1)),g[i]=1ll*g[i-1]*pg[i]%mod,gi[i]=1ll*gi[i-1]*qpower(pg[i],mod-2)%mod,
        pf[i]=f[i],f[i]=1ll*f[i]*f[i-1]%mod,fi[i]=1ll*fi[i]*fi[i-1]%mod;
    int lim=min(n,3000);
    for(int i=0;i<=lim;i++)gd[0][i]=gd[i][0]=i,sgd[i][0]=sgd[0][i]=sgi[0][i]=sgi[i][0]=1;
    for(int i=1;i<=lim;i++)
    {
        for(int j=1;j<i;j++)
        {
            gd[i][j]=j<i-j?gd[i-j][j]:gd[j][i-j];
            sgd[i][j]=1ll*sgd[i-1][j]*sgd[i][j-1]%mod*sgi[i-1][j-1]%mod*gd[i][j]%mod;
            sgi[i][j]=1ll*sgi[i-1][j]*sgi[i][j-1]%mod*sgd[i-1][j-1]%mod*inv[gd[i][j]]%mod;
        }
        gd[i][i]=i;
        sgd[i][i]=1ll*sgd[i][i-1]*sgd[i][i-1]%mod*sgi[i-1][i-1]%mod*i%mod;
        sgi[i][i]=1ll*sgi[i][i-1]*sgi[i][i-1]%mod*sgd[i-1][i-1]%mod*inv[i]%mod;
    }
}
int S(int n){return 1ll*n*(n+1)/2%(mod-1);}
void calc1(int A,int B,int C)
{
    s1=1ll*s1*qpower(fac[A],1ll*B*C%(mod-1))%mod;
    s2=1ll*s2*qpower(ffac[A],1ll*S(B)*S(C)%(mod-1))%mod;
    int n=min(A,min(B,C));
    for(int i=1,lt;i<=n;i=lt+1)
    {
        lt=min(A/(A/i),min(B/(B/i),C/(C/i)));int t=1ll*(B/i)*(C/i)%(mod-1);
        s3=1ll*s3*qpower(1ll*pphi[lt]*iphi[i-1]%mod,1ll*(A/i)*t%(mod-1))%mod*qpower(fac[A/i],(1ll*t*(sphi[lt]-sphi[i-1])%(mod-1)+mod-1)%(mod-1))%mod;
    }
}
int S(int n,int m)
{
    if(n>m)swap(n,m);if(n<=3000&&m<=3000)return sgd[m][n];int s=1,i;
    for(i=1;i*i<=n;i++)
        s=1ll*s*qpower(pf[i],1ll*(n/i)*(m/i)%(mod-1))%mod;
    for(int lt;i<=n;i=lt+1)
    {
        lt=min(n/(n/i),m/(m/i));
        s=1ll*s*qpower(1ll*f[lt]*fi[i-1]%mod,1ll*(n/i)*(m/i)%(mod-1))%mod;
    }
    return s;
}
int Inv(int x){return qpower(x,mod-2);}
void calc2(int A,int B,int C)
{
    int n=min(A,B);int t1=1,t2=1,t3=1,lstans=1,lta=0,ltb=0,i,ta,tb,tc;
    for(i=1;i*i<=n;i++)
    {
        ta=A/i,tb=B/i;
        t1=1ll*t1*qpower(pf[i],1ll*ta*tb%(mod-1))%mod;
        t2=1ll*t2*qpower(pg[i],1ll*S(ta)*S(tb)%(mod-1))%mod;
    }
    for(int lt;i<=n;i=lt+1)
    {
        ta=A/i,tb=B/i;lt=min(A/ta,B/tb);
        t1=1ll*t1*qpower(1ll*f[lt]*fi[i-1]%mod,1ll*ta*tb%(mod-1))%mod;
        t2=1ll*t2*qpower(1ll*g[lt]*gi[i-1]%mod,1ll*S(ta)*S(tb)%(mod-1))%mod;
    }
    s1=1ll*s1*qpower(t1,mod-1-C)%mod;
    s2=1ll*s2*qpower(t2,mod-1-S(C))%mod;
    n=min(min(A,B),C);
    for(i=1;i*i<=n;i++)
    {
        t3=1ll*t3*qpower(lstans=S(A/i,B/i),1ll*(C/i)*phi[i]%(mod-1))%mod;
        t3=1ll*t3*qpower(dphi[i],1ll*(A/i)*(B/i)%(mod-1)*(C/i)%(mod-1))%mod;
    }
    for(int lt;i<=n;i=lt+1)
    {
        ta=A/i,tb=B/i,tc=C/i;lt=min(A/ta,min(B/tb,C/tc));
        if(lta==ta&&ltb==tb)t3=1ll*t3*qpower(lstans,1ll*tc*(sphi[lt]-sphi[i-1])%(mod-1))%mod;
        else
        {
            int t=S(ta,tb);lta=ta,ltb=tb;
            t3=1ll*t3*qpower(t,1ll*tc*(sphi[lt]-sphi[i-1])%(mod-1))%mod;
            lstans=t;
        }
//        t3=1ll*t3*qpower(S(ta,tb),(1ll*tc*(sphi[lt]-sphi[i-1])%(mod-1)+mod-1)%(mod-1))%mod;
        t3=1ll*t3*qpower(1ll*pphi[lt]*iphi[i-1]%mod,1ll*ta*tb%(mod-1)*tc%(mod-1))%mod;
    }
    s3=1ll*s3*qpower(t3,mod-2)%mod;
}
int main()
{
    scanf("%d%d",&T,&mod);int mx=0;
    for(int i=1;i<=T;i++)scanf("%d%d%d",&q[i].a,&q[i].b,&q[i].c),mx=max(mx,max(max(q[i].a,q[i].b),q[i].c));
    make(mx);
    for(int i=1;i<=T;i++)
    {
        A=q[i].a,B=q[i].b,C=q[i].c;s1=s2=s3=1;
        calc1(A,B,C);calc1(B,A,C);
        calc2(A,B,C),calc2(A,C,B);
        printf("%d %d %d\n",s1,s2,s3);
    }
}