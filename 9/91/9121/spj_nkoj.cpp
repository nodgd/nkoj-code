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

const int MAX_N = 200000 + 5;
int T, N, K;
int a[MAX_N], c[MAX_N];
pair<int,int> p[MAX_N];

int solve() {
    for (int i = 1; i <= N; i ++) {
        c[a[i]] ++;
    }
    int ans = 1e9, ansx, ansy;
    for (int x = 1, y = 1, t = -N; x <= N; t -= c[x] * 2, x ++) {
        for (; y <= N && t < K; y ++) {
            t += c[y] * 2;
        }
        if (t >= K && ans > y - x) {
            ans = y - x;
            ansx = x;
            ansy = y - 1;
        }
    }
    for (int i = 1; i <= N; i ++) {
        c[a[i]] = 0;
    }
    return ansy - ansx;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        judge_exit(0, "file error");
    }

    fscanf(fin, "%d", &T);
    for (int t = 1; t <= T; t ++) {
        fscanf(fin, "%d%d", &N, &K);
        for (int i = 1; i <= N; i ++) {
            fscanf(fin, "%d", &a[i]);
        }
        int L = solve();

        int x, y, l, r;
        if (fscanf(fout, "%d%d", &x, &y) != 2 ||
            x < 1 || x > N || y < 1 || y > N || x > y ||
            y - x != L) {
            sprintf(buf, "case %d: range error", t);
            judge_exit(0, buf);
        }
        for (int i = 1; i <= K; i ++) {
            if (fscanf(fout, "%d%d", &l, &r) != 2 ||
                l < 1 || l > N || r < 1 || r > N || l > r) {
                sprintf(buf, "case %d: interval error");
                judge_exit(0, buf);
            }
            p[i].first = l;
            p[i].second = r;
        }
        sort(p + 1, p + 1 + K);
        p[0].second = 0;
        p[K + 1].first = N + 1;
        for (int i = 1; i <= K; i ++) {
            if (p[i].first != p[i - 1].second + 1 ||
                p[i].second != p[i + 1].first - 1) {
                sprintf(buf, "case %d: interval intersection error");
                judge_exit(0, buf);
            }
            r = p[i].second;
            l = 0;
            for (int j = p[i].first; j <= p[i].second; j ++) {
                l += x <= a[j] && a[j] <= y ? 1 : -1;
            }
            if (l <= 0) {
                sprintf(buf, "case %d: interval count error");
                judge_exit(0, buf);
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        judge_exit(0, "extra output");
    }
    judge_exit(1, "ok");
    return 0;
}