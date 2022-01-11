#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    exit(0);
}

const int MAX_N = 100000 + 5;

int T, N, L, n;
int a[MAX_N], g[MAX_N], p[MAX_N], s[MAX_N], vis[MAX_N];

bool check() {
    if (p[1] != 1) return 0;
    if (s[N] != 1) return 0;
    if (p[N] != s[1]) return 0;
    L = p[N];
    p[0] = s[N + 1] = 0;
    for (int i = 1; i <= N; i ++) {
        if (p[i] + s[i] < L + 1) return 0;
        if (p[i] == p[i - 1] + 1 && s[i] == s[i + 1] + 1 && p[i] + s[i] != L + 1) return 0; 
    }
    return 1;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) judge_exit(0, "file error");

    fscanf(fin, "%d", &T);
    for (int t = 1; t <= T; t ++) {
        fscanf(fin, "%d", &N);
        for (int i = 1; i <= N; i ++) fscanf(fin, "%d", &p[i]);
        for (int i = 1; i <= N; i ++) fscanf(fin, "%d", &s[i]);

        if (check()) {
            if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "Yes")) judge_exit(0, "expect Yes");
            for (int i = 1; i <= N; i ++) {
                if (fscanf(fout, "%d", &a[i]) != 1) judge_exit(0, "a[i] out of range");
                if (a[i] < 1 || a[i] > N || vis[a[i]] == t) judge_exit(0, "a[i] not permutation");
                vis[a[i]] = t;
            }
            g[n = 0] = 0;
            for (int i = 1; i <= N; i ++) {
                int j = lower_bound(g, g + n + 1, a[i]) - g;
                g[j] = a[i];
                n = max(n, j);
                if (n != p[i]) judge_exit(0, "a[i] wrong answer");
            }
            g[n = 0] = -1e9;
            for (int i = N; i >= 1; i --) {
                int j = lower_bound(g, g + n + 1, -a[i]) - g;
                g[j] = -a[i];
                n = max(n, j);
                if (n != s[i]) judge_exit(0, "a[i] wrong answer");
            }
        } else {
            if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "No")) judge_exit(0, "expect No");
        }
    }
    if (fscanf(fout, "%s", buf) == 1) judge_exit(0, "extra output");
    judge_exit(1, "ok");
    return 0;
}