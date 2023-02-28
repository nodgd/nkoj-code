#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    exit(0);
}

typedef long long i64;
const int MAX_N = 5 + 5;

int N, M;
i64 a[MAX_N][MAX_N], ax[MAX_N], ay[MAX_N];
i64 res_out, res_ans;

namespace From_atcoder {
    // https://atcoder.jp/contests/agc061/submissions/38862713
    const int M=1e9;
    int n,m,x[6],y[6],a[6][6],b[6][6],D;
    inline bool chk(int n,int m,int*x,int*y,int a[][6],int d){
        for(int i=1;i<=n;++i) x[i]=i;
        for(int i=1;i<=m;++i) y[i]=d+M+i;
        for(bool flg=1;flg&&x[n]<=y[m];){
            flg=0;
            for(int i=1;i<n;++i) if(x[i]>=x[i+1]) x[i+1]=x[i]+1,flg=1;
            for(int i=m;--i;) if(y[i]>=y[i+1]) y[i]=y[i+1]-1,flg=1;
            for(int i=1;i<=n;++i) for(int j=1;j<=m;++j)
                if(x[i]*1ll*y[j]>a[i][j]+d) y[j]=(a[i][j]+d)/x[i],flg=1;
                else if(x[i]*1ll*y[j]<a[i][j]-d) if(y[j]<=0) return false;else x[i]=(a[i][j]-d+y[j]-1)/y[j],flg=1;
            for(int i=1;i<=m;++i) if(y[i]<=0) return false;
        }
        return x[n]<=y[m];
    }
    i64 main(){
        n = ::N, m = ::M;
        for(int i=1;i<=n;++i) {
            for(int j=1;j<=m;++j) {
                a[i][j] = ::a[i][j];
                b[j][i]=a[i][j];
            }
        }
        for(int l=0,r=M,md;l<r;D=l){
            md=l+r>>1;
            if(chk(n,m,x,y,a,md)) r=md;
            else if(chk(m,n,y,x,b,md)) r=md;
            else l=md+1;
        }
        return D;
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            fscanf(fin, "%lld", &a[i][j]);
        }
    }
    res_ans = From_atcoder::main();

    if (fscanf(fout, "%lld", &res_out) != 1 ||
        res_out != res_ans) {
        quitf(0, "wrong answer, line 1");
    }
    for (int i = 1; i <= N; i ++) {
        if (fscanf(fout, "%lld", &ax[i]) != 1 ||
            ax[i] < 1 || ax[i] > 2e9 ||
            i > 1 && ax[i] < ax[i - 1]) {
            quitf(0, "wrong answer, line 2");
        }
    }
    for (int i = 1; i <= M; i ++) {
        if (fscanf(fout, "%lld", &ay[i]) != 1 ||
            ay[i] < 1 || ay[i] > 2e9 ||
            i > 1 && ay[i] < ay[i - 1]) {
            quitf(0, "wrong answer, line 3");
        }
    }
    res_out = 0;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            i64 t = ax[i] * ay[j] - a[i][j];
            t = t >= 0 ? t : -t;
            res_out = res_out < t ? t : res_out;
        }
    }
    if (res_out != res_ans) {
        quitf(0, "wrong answer");
    }

    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}