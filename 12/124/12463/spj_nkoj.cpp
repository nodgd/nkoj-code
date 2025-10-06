#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <unordered_map>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    //printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 30 + 5;

int N, P, K, a[MAX_N], c[MAX_N];

namespace std_from_nowcoder {
    int n,mod,a[35],f[35],n1,n2;
    int C[35][35],z[35][35],g[35],gg[35],c[35];
    int o1[1<<15][35],o2[1<<15][35];
    typedef unsigned long long ull;
    ull se=1313131313131313131,wz[35];
    ull ran(){
        return se^=se<<13,se^=se>>7,se^=se<<17,se;
    }
    int sol(){
        unordered_map<ull,int>mp;
        for(int S=0;S<(1<<n2);++S){
            ull hs=0;
            for(int i=1;i<=n;++i)hs+=o2[S][i]%gg[i]*wz[i];
            mp[hs]=S;
        }
        for(int S=0;S<(1<<n1);++S){
            ull hs=0;
            for(int i=1;i<=n;++i)hs+=(gg[i]-o1[S][i]%gg[i])%gg[i]*wz[i];
            auto it=mp.find(hs);
            if(it!=mp.end()){
                int SS=(*it).second;
                return SS<<n1|S;
            }
        }
        return -1;
    }
    void exgcd(int a,int b,int &x,int &y){
        if(!b){
            x=1,y=0;return;
        }
        exgcd(b,a%b,x,y);
        int z=x;x=y,y=z-a/b*y;
    }
    int niyuan(int a,int b){
        int x=0,y=0;
        exgcd(a,b,x,y);
        return (x%b+b)%b;
    }
    int A[35];
    int fuyuan(){
        int cj=1;
        for(int i=1;i<=n;++i){
            int he=0;
            for(int j=1;j<=n;++j)he=(he+1ll*z[i][j]*f[j])%mod;
            int cc=cj/g[i],hh=he/g[i],mm=mod/g[i];
            c[i-1]=1ll*hh*niyuan(cc,mm)%mm;
            cj=1ll*cj*i%mod;
        }
        int h=-1;
        for(int i=n-1;i>=0;--i){
            A[++h]=0;
            for(int j=h-1;j>=0;--j){
                A[j+1]=(A[j+1]+A[j])%mod;
                A[j]=1ll*(mod-i-1)*A[j]%mod;
            }
            A[0]=(A[0]+c[i])%mod;
        }
        int k=0;
        for(int i=1;i<n;++i)if(A[i])k=i;
        return k;
        // printf("%d\n",k);
        // for(int i=0;i<=k;++i)printf("%d ",(A[i]+mod)%mod);
    }
    int main(){
        // scanf("%d%d",&n,&mod);
        n = ::N, mod = ::P;
        for(int i=1;i<=n;++i)a[i]=::a[i];//scanf("%d",&a[i]);
        for(int i=0;i<=n;++i){
            C[i][0]=1;
            for(int j=1;j<=i;++j)C[i][j]=(C[i-1][j]+C[i-1][j-1])%mod;
        }
        for(int k=0;k<n;++k){
            z[k+1][k+1]=1;
            for(int i=0;i<k;++i){
                for(int j=0;j<n;++j)z[k+1][j]=(z[k+1][j]+1ll*(mod-C[k][i])*z[i+1][j])%mod;
            }
        }
        int cj=1;
        for(int i=0;i<n;++i){
            g[i+1]=__gcd(cj,mod);
            cj=1ll*cj*(i+1)%mod;
        }
        n1=n>>1,n2=n-n1;
        for(int S=0;S<(1<<n1);++S){
            for(int i=1;i<=n1;++i){
                f[i]=(a[i]+((S>>(i-1)&1)?1:-1)+mod)%mod;
            }
            for(int i=1;i<=n;++i){
                int he=0;
                for(int j=1;j<=n1;++j)he=(he+1ll*z[i][j]*f[j])%mod;
                o1[S][i]=he;
            }
        }
        for(int S=0;S<(1<<n2);++S){
            for(int i=1;i<=n2;++i){
                f[n1+i]=(a[n1+i]+((S>>(i-1)&1)?1:-1)+mod)%mod;
            }
            for(int i=1;i<=n;++i){
                int he=0;
                for(int j=n1+1;j<=n;++j)he=(he+1ll*z[i][j]*f[j])%mod;
                o2[S][i]=he;
            }
        }
        for(int i=1;i<=n;++i)wz[i]=ran();
        int L=1,R=n;
        while(L<=R){
            int mid=(L+R)>>1;
            for(int i=1;i<=n;++i)gg[i]=(i<=mid?g[i]:mod);
            int zt=sol();
            if(zt==-1)L=mid+1;
            else R=mid-1;
        }
        if(L>n){
            // puts("-1");return 0;
            return -1;
        }
        for(int i=1;i<=n;++i)gg[i]=(i<=L?g[i]:mod);
        int SS=sol();
        for(int i=1;i<=n;++i)f[i]=(a[i]+((SS>>(i-1)&1)?1:-1)+mod)%mod;
        // fuyuan();
        // return 0;
        return fuyuan();
    }
}


int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d%d", &N, &P);
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d", &a[i]);
    }
    int Ans = std_from_nowcoder::main();
    if (fscanf(fout, "%d", &K) != 1 || K != Ans) {
        sprintf(buf, "line 1, read %d but expect %d", K, Ans);
        quitf(0, buf);
    }
    if (K != -1) {
        for (int i = 0; i <= K; i ++) {
            if (fscanf(fout, "%d", &c[i]) != 1 || c[i] < 0 || c[i] >= P) {
                quitf(0, "line 2, read c[i] failed");
            }
        }
        for (int i = 1; i <= N; i ++) {
            int y = 0;
            for (int j = K; j >= 0; j --) {
                y = (1ll * y * i + c[j]) % P;
            }
            y -= a[i], y += y < 0 ? P : 0;
            if (y != 0 && y != 1 && y != P - 1) {
                quitf(0, "wrong answer");
            }
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}