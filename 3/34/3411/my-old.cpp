#include <cstdio>
#include <cstdlib>
#include <complex>
#include <cmath>
using namespace std;
const int maxn=55;
const int maxm=105;
const int maxt=20005;
const int maxf=65555;
const double PI=3.1415926535897932384626433832795;
int N,M,T,X0;
int x[maxm],y[maxm],z[maxm],nExt[maxm],lAst[maxm];
int dis[maxn],Q[maxn];
bool F[maxn];
double pe[maxm][maxt],wu[maxn][maxt];
inline void _getnum(int &xx)
{
    char tt=getchar();
    while(tt<'0'||tt>'9')tt=getchar();
    for(xx=0;tt>='0'&&tt<='9';tt=getchar())xx=xx*10+(tt-'0');
}
void _dijkstra()
{
    int i,j,k,t;
    for(i=1;i<=N;i++)
        dis[i]=999999999;
    dis[N]=0;
    for(i=1;i<N;i++)
    {
        t=999999999,k=0;
        for(j=1;j<=N;j++)
            if(F[j]==false&&t>dis[j])
                t=dis[j],k=j;
        if(k==0)break;
        F[k]=true;
        for(j=lAst[k];j>0;j=nExt[j])
            if(dis[x[j]]>dis[k]+z[j])
                dis[x[j]]=dis[k]+z[j];
    }
}
complex<double> mutl_A[maxf],mutl_B[maxf],fft_pow[maxf];
void _fft(complex<double> *A,int n,int ty)
{
    int i,j,k,m;
    complex<double> t0,t1;
    for(i=0;i<n;i++)
    {
        for(j=0,k=i,m=1;m<n;m<<=1,j=(j<<1)|(k&1),k>>=1);
        if(i<j)t0=A[i],A[i]=A[j],A[j]=t0;
    }
    fft_pow[0]=1;
    for(m=1;m<n;m<<=1)
    {
        t0=exp(complex<double>(0,ty*PI/m));
        for(i=1;i<m;i++)
            fft_pow[i]=fft_pow[i-1]*t0;
        for(k=0;k<n;k+=(m<<1))
            for(i=k;i<k+m;i++)
            {
                t0=A[i];t1=A[i+m]*fft_pow[i-k];
                A[i]=t0+t1;A[i+m]=t0-t1;
            }
    }
    if(ty==1)return;
    for(i=0;i<n;i++)
        A[i]/=n;
}
//double tmp[maxf];
void _spfa()
{
    int i,j,k,t,n,u,v,jj,head=1,bottom=0;
    double *w,td;
    for(i=1;i<=N;i++)F[i]=false;
    for(i=1;i<N;i++)
        for(j=0;j<=T;j++)
            wu[i][j]=dis[i]+X0;
    Q[0]=N;
    while(head!=bottom)
    {
        t++;
        v=Q[bottom++];
        if(bottom>50)bottom=0;
        F[v]=false;
        for(jj=lAst[v];jj>0;jj=nExt[jj])
        {
            u=x[jj];w=wu[u];
            for(n=1;n<=T+T+T;n<<=1);
            for(i=0;i<=T;i++)mutl_A[i]=pe[jj][i];
            for(i=T+1;i<n;i++)mutl_A[i]=0;
            for(i=0;i<=T;i++)mutl_B[i]=dis[v]+X0;
            for(i=T;i<=T+T;i++)mutl_B[i]=wu[v][i-T];
            for(i=T+T+1;i<n;i++)mutl_B[i]=0;
            _fft(mutl_A,n,1);_fft(mutl_B,n,1);
            for(i=0;i<n;i++)mutl_A[i]*=mutl_B[i];
            _fft(mutl_A,n,-1);
            
            //for(i=1;i<=T;i++)tmp[i]=mutl_A[i+T].real()+z[jj];
            
            for(i=1,k=0;i<=T;i++)
                if(w[i]>(td=mutl_A[i+T].real()+z[jj])+1e-12)
                    k=1,w[i]=td;
            if(k==1&&F[u]==false)
            {
                F[u]=true;
                Q[head++]=u;
                if(head>50)head=0;
            }
        }
    }
}
int main()
{
    //freopen("datax.in","r",stdin);
    int i,j,k,t;
    _getnum(N);_getnum(M);_getnum(T);_getnum(X0);
    for(i=1;i<=M;i++)
    {
        _getnum(x[i]);_getnum(y[i]);_getnum(z[i]);
        nExt[i]=lAst[y[i]];lAst[y[i]]=i;
        for(j=1;j<=T;j++)_getnum(t),pe[i][j]=1e-5*t;
    }
    _dijkstra();
    _spfa();
    if(wu[1][T]<0)wu[1][T]=0;
    printf("%.6lf\n",wu[1][T]);
    return 0;
}