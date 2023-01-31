#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
int pid;
char buf[1 << 20];

void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 200000 + 5;

int T, N, ans;
struct Rectangle {
    int u, d, l, r;
} a[MAX_N], b[MAX_N];
struct Segment {
    int l, r;
} e[MAX_N];
int E, ev[MAX_N << 1], es[MAX_N];

namespace william556 {
    const int N=2e5+5;
    int n;
    struct node{
        int l,r,u,d,id;
    }a[N],b[N];
    int tag1[N],tag2[N];
    void solve(){
        n=::N;
        for(int i=1;i<=n;i++){
            a[i].u=::a[i].u;
            a[i].d=::a[i].d;
            a[i].l=::a[i].l;
            a[i].r=::a[i].r;
            a[i].id=i;
        }
        sort(a+1,a+n+1,[](node a,node b){return a.l<b.l;});
        int r1=0,r2=0;
        for(int i=1;i<=n;i++){
            tag1[i]=tag2[i]=2e9;
            if(a[i].u<a[i].d){
                if(r1>=a[i].r)a[i].u=2;
                if(r2>=a[i].r)a[i].d=1;
            }
            if(a[i].u>a[i].d)continue;
            if(a[i].d==1){
                if(r1<a[i].r){
                    a[i].l=max(a[i].l,r1+1);
                    r1=a[i].r;
                }else a[i].l=a[i].r+1;
                continue;
            }
            if(a[i].u==2){
                if(r2<a[i].r){
                    a[i].l=max(a[i].l,r2+1);
                    r2=a[i].r;
                }else a[i].l=a[i].r+1;
                continue;
            }
            tag1[i-1]=a[i].l-1;
            r1=a[i].r;
            tag2[i-1]=a[i].l-1;
            r2=a[i].r;
        }
        tag1[n+1]=tag2[n+1]=2e9;
        ans=0;
        for(int i=n;i>=1;i--){
            tag1[i]=min(tag1[i],tag1[i+1]);
            tag2[i]=min(tag2[i],tag2[i+1]);
            if(a[i].u==1)a[i].r=min(a[i].r,tag1[i]);
            if(a[i].d==2)a[i].r=min(a[i].r,tag2[i]);
            b[a[i].id]=a[i];
            if(a[i].u<=a[i].d&&a[i].l<=a[i].r)ans+=(a[i].d-a[i].u+1)*(a[i].r-a[i].l+1);
        }
    }
}

int check_row(int row) {
    E = 0;
    for (int i = 1; i <= N; i ++) {
        if (row < b[i].u || b[i].d < row) continue;
        ev[++ E] = b[i].l;
        ev[++ E] = b[i].r + 1;
    }
    sort(ev + 1, ev + 1 + E);
    E = unique(ev + 1, ev + 1 + E) - ev - 1;
    for (int i = 1; i <= N; i ++) {
        if (row < b[i].u || b[i].d < row) continue;
        int l = lower_bound(ev + 1, ev + 1 + E, b[i].l) - ev;
        int r = lower_bound(ev + 1, ev + 1 + E, b[i].r + 1) - ev;
        es[l] ++, es[r] --;
    }
    int res = 0;
    for (int i = 1; i <= E; i ++) {
        es[i] += es[i - 1];
        if (es[i] > 1) {
            quitf(0, "wrong answer: intersect");
        }
        if (es[i]) {
            res += ev[i + 1] - ev[i];
        }
    }
    for (int i = 1; i <= E; i ++) {
        es[i] = 0;
    }
    return res;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &T);
    for (int tid = 1; tid <= T; tid ++) {
        fscanf(fin, "%d", &N);
        for (int i = 1; i <= N; i ++) {
            fscanf(fin, "%d%d%d%d", &a[i].u, &a[i].l, &a[i].d, &a[i].r);
        }
        william556::solve();
        int res = 0;
        if (fscanf(fout, "%d", &res) != 1) {
            quitf(0, "read area failed");
        }
        if (res != ans) {
            fprintf(stderr, "ans=%d, res=%d\n", ans, res);
            quitf(0, "wrong answer: area");
        }
        
        for (int i = 1; i <= N; i ++) {
            if (fscanf(fout, "%d%d%d%d", &b[i].u, &b[i].l, &b[i].d, &b[i].r) != 4) {
                quitf(0, "read rectangle failed");
            }
            if (b[i].u) {
                if (a[i].u > b[i].u || b[i].u > b[i].d || b[i].d > a[i].d ||
                    a[i].l > b[i].l || b[i].l > b[i].r || b[i].r > a[i].r) {
                    quitf(0, "invalid sub-rectangle");
                }
            } else {
                if (b[i].u || b[i].d || b[i].l || b[i].d) {
                    quitf(0, "invalid sub-rectangle");
                }
            }
        }
        res = check_row(1) + check_row(2);
        if (res != ans) {
            quitf(0, "wrong answer: total area");
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
	return 0;
}