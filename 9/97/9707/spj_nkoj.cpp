#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void judge_exit(int sco) {
    printf("%d\n", sco);
    exit(0);
}

const int MAX_N = 200000 + 5;

int T, N, S, ans;
int a[MAX_N], b[MAX_N], cnt[MAX_N], cnt_[MAX_N], ins[MAX_N];
int elast[MAX_N], ey[MAX_N], enext[MAX_N];

void dfs(int u) {
    cnt[u] = 0, ins[u] = 1;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (ins[v]) ans = 0;
        if (cnt[v]) dfs(v);
    }
    ins[u] = 0, elast[u] = 0;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        judge_exit(0);
    }

    for (fscanf(fin, "%d", &T); T --; ) {
        fscanf(fin, "%d", &N);
        for (int i = 1; i <= N; i ++) {
            fscanf(fin, "%d", &a[i]);
            cnt[a[i]] ++;
        }
        S = 0;
        for (int i = 1; i <= N; i ++) {
            if (fscanf(fout, "%d", &b[i]) != 1 ||
                b[i] < 1 || b[i] > N) {
                judge_exit(0);
            }
            cnt_[b[i]] ++;
        }
        for (int i = 1; i <= N; i ++) {
            if (cnt[i] != cnt_[i]) {
                judge_exit(0);
            }
            cnt_[i] = 0;
        }
        for (int i = 1; i <= N; i ++) {
            S = cnt[S] < cnt[b[i]] ? b[i] : S;
        }
        
        for (int i = 1; i <= N; i ++) {
            if (a[i] == S || b[i] == S) continue;
            ey[i] = b[i];
            enext[i] = elast[a[i]];
            elast[a[i]] = i;
        }
        ans = 1;
        for (int i = 1; i <= N; i ++) {
            if (cnt[i]) dfs(i);
        }
        if (!ans) {
            judge_exit(0);
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0);
    }
    judge_exit(1);
    return 0;
}