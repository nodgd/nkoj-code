#include <cstdio>
#include <cstdlib>
#include <cstring>
#include<algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}
const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, fin), rp = rb, *rp ++) : *rp ++;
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

typedef long long i64;
const int MAX_N = 100000 + 5;
const int MAX_K = 20 + 5;
const i64 INF64 = 1e18;
int N, K, X, a[MAX_N];
int f[MAX_N][MAX_K];
int Ans, ans, g1[MAX_K], g2[MAX_K];

namespace std_cpp {
    const int N = 100010, K = 22;
    typedef long long ll;
    const int inf=0x3f3f3f3f;
    struct node{
        bool type;
        int x,y;
    }w;
    int d1[N],d2[N],s1[N][K],s2[N][K],a[N];
    int n,k,p[N],X,ans,f[N][K],f1[N][K],f2[N][K];
    bool cmp(int a,int b){return d1[a]>d1[b];}
    void work(int k)
    {
        for(int i=1;i<=n;i++)
            d1[i]=f1[i][k],d2[i]=f2[i][k+1],p[i]=i;
        sort(p+1,p+n+1,cmp);
        long long x;
        for(int i=1,j=2,d;j<=n;j++)
            if(d2[p[j]]>d2[p[i]])
            {
                x=1ll*d1[p[j]]+d2[p[i]]+X,d=x-2*d1[p[j]];
                if(x<ans&&0<=d&&d<=X*2)
                    ans=x,w=(node){1,k,d};
                i=j;
            }
    }
    int s[N];
    ll _abs(int a){return a>0?a:-a;}
    void check(int x,int y,ll val)
    {if(s[x]>val) s[x]=val,a[x]=y;}
    int main()
    {
        // n=rd(),k=rd(),X=rd();
        n=::N,k=::K,X=::X;
        ans=inf+inf;
        for(int i=1;i<=n;i++)
        {
            for(int j=1;j<=k;j++)
                // f[i][j]=rd();
                f[i][j]=::f[i][j];
            f1[i][0]=f2[i][k+1]=inf;
            for(int j=1;j<=k;j++)
                f1[i][j]=min(f1[i][j-1]+X,f[i][j]);
            for(int j=k;j;j--)
                f2[i][j]=min(f2[i][j+1]+X,f[i][j]);
        }
        for(int i=1;i<=n;i++)
            for(int j=1;j<=k;j++)
                s1[i][j]=max(s1[i-1][j],min(f1[i][j],f2[i][j]));
        for(int i=n;i;i--)
            for(int j=1;j<=k;j++)
                s2[i][j]=max(s2[i+1][j],min(f1[i][j],f2[i][j]));
        for(int i=1;i<=n;i++)
            for(int j=1,z;j<=k;j++)
            {
                z=max(s1[i-1][j],s2[i+1][j]);
                if(f[i][j]>=z&&f[i][j]+z<ans) ans=f[i][j]+z,w=(node){0,i,j};
            }
        for(int i=1;i<=k;i++) if(s1[n][k]*2<ans) ans=s1[n][k]*2,w=(node){1,i,0};
        for(int i=1;i<k;i++) work(i);
        return ans;
        // printf("%d\n",ans);
        // for(int i=1;i<=n;i++) s[i]=inf*2;
        // if(w.type==0)
        // {
        //     for(int i=1;i<=n;i++)
        //         for(int j=1;j<=k;j++)
        //             check(i,j,_abs(j-w.y)*X+f[i][j]);
        //     a[w.x]=w.y;
        // }
        // else
        // {
        //     for(int i=1;i<=n;i++)
        //         for(int j=1;j<=w.x;j++)
        //             check(i,j,2ll*(w.x-j)*X+w.y+2*f[i][j]);
        //     for(int i=1;i<=n;i++)
        //         for(int j=w.x+1;j<=k;j++)
        //             check(i,j,2ll*(j-w.x)*X-w.y+2*f[i][j]);
        // }
        // for(int i=1;i<=n;i++) printf("%d ",a[i]);
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }
    
    N = read_int(), K = read_int(), X = read_int();
    if (fscanf(fout, "%lld", &ans) != 1) {
        quitf(0, "line 1, read int failed");
    }
    for (int i = 1; i <= N; i ++) {
        if (fscanf(fout, "%d", &a[i]) != 1 || a[i] < 1 || a[i] > K) {
            quitf(0, "line 2, read int in [1,K] failed");
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= K; j ++) {
            f[i][j] = read_int();
        }
    }

    Ans = std_cpp::main();
    if (ans != Ans) {
        quitf(0, "line 1, wrong answer");
    }
    for (int i = 1; i <= N; i ++) {
        int k = a[i], t = f[i][k];
        if (g1[k] < t) g2[k] = g1[k], g1[k] = t;
        else if (g2[k] < t) g2[k] = t;
    }
    ans = 0;
    for (int i = 1; i <= K; i ++) {
        if (g1[i] && g2[i]) {
            int t = g1[i] + g2[i];
            if (ans < t) ans = t;
        }
        for (int j = i + 1; j <= K; j ++) {
            if (g1[i] && g1[j]) {
                int t = g1[i] + g1[j] + X * (j - i);
                if (ans < t) ans = t;
            }
        }
    }
    if (ans != Ans) {
        quitf(0, "line 2, wrong answer");
    }
    quitf(1, "ok");
    return 0;
}