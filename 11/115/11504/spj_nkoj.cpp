#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 100000 + 5;

int N, M;
int a[MAX_N], b[MAX_N], f[MAX_N];
char c[MAX_N];

namespace hyx_std {
    const int N = 100005;
    int n,m,s[N],f[N];
    int bol[N],pos[N],way[N];
    bool check(int len){
        int now=1;
        for(int i=1;i<=n;i++){
            pos[i]=f[now];
            bol[i]=0;
            if(pos[i]>=s[i]){
                way[i]=1;
                while(f[now]<=s[i]+len) now++;
            }
            else{
                way[i]=0;
                if(pos[i]<s[i]-len) return 0;
                if(i>1&&pos[i-1]>=s[i]-len&&way[i-1]==0){
                    bol[i]=1;
                    while(f[now]<=s[i-1]+len) now++;
                }
                else{
                    while(f[now]<=s[i]) now++;
                }
            }
        }
        return now==m+1;
    }
    int main(){
        n = ::N, m = ::M;
        for(int i=1;i<=n;i++) s[i] = ::a[i];
        for(int i=1;i<=m;i++) f[i] = ::b[i];
        f[m+1]=2e9+5;
        int l=0,r=1e9;
        while(l<=r){
            int mid=(l+r)/2;
            if(check(mid)) r=mid-1;
            else l=mid+1;
        }
        if(l>1e9)return -1;
        return l;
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
        fscanf(fin, "%d", &a[i]);
    }
    for (int i = 1; i <= M; i ++) {
        fscanf(fin, "%d", &b[i]);
    }
    int Ans = hyx_std::main(), ans;
    if (fscanf(fout, "%d", &ans) != 1) {
        quitf(0, "invalid output, read line 1 failed");
    }
    if (ans != Ans) {
        quitf(0, "wrong answer, line 1");
    }
    if (Ans != -1) {
        if (fscanf(fout, "%s", c + 1) != 1 || strlen(c + 1) != N) {
            quitf(0, "invalid output, read line 2 failed");
        }
        for (int i = 1; i <= N; i ++) {
            if (c[i] != 'L' && c[i] != 'R') {
                quitf(0, "invalid output, neight 'L' nor 'R'");
            }
        }
        for (int i = 1, j = 1; i <= N; i ++) {
            if (c[i] == 'R') continue;
            for (; j <= M && b[j] < a[i] - ans; j ++);
            for (; j <= M && b[j] <= a[i]; j ++) f[j] |= 1;
        }
        for (int i = N, j = M; i >= 1; i --) {
            if (c[i] == 'L') continue;
            for (; j >= 1 && b[j] > a[i] + ans; j --);
            for (; j >= 1 && b[j] >= a[i]; j --) f[j] |= 1;
        }
        for (int j = 1; j <= M; j ++) {
            if (!f[j]) {
                quitf(0, "wrong answer");
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}