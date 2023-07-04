#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(1);
char buf[1 << 20];
void quitf(const char* rep) {
    fprintf(stderr, "%s\n", rep);
    exit(1);
}

const int MAX_N = 100000 + 5;

int T, N;
int f[MAX_N][3], g[MAX_N][3];
vector<int> p[MAX_N][3];

bool solve() {
    int n[3] = {}, q[3] = {};
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j < 3; j ++) {
            if (f[i][j] % 3) {
                return false;
            } else if (f[i][j]) {
                p[f[i][j] / 3][j].push_back(i);
                q[j] = i;
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j < 3; j ++) {
            if (p[i][j].size()) {
                shuffle(p[i][j].begin(), p[i][j].end(), Rand);
            }
        }
    }
    if (!q[0] || !q[1] || !q[2]) {
        return false;
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j < 3; j ++) {
            n[j] = p[i][j].size();
        }
        if (n[0] != n[1] || n[1] != n[2] || n[0] % i) {
            return false;
        }
        for (int jj = 0; jj < n[0]; jj += i) {
            for (int j = jj; j < jj + i; j ++) {
                g[p[i][0][j]][0] = p[i][1][j];
                g[p[i][1][j]][1] = p[i][2][j];
                g[p[i][2][j]][2] = p[i][0][j + 1 < jj + i ? j + 1 : jj];
            }
        }
    }
    for (int j = 0; j < 3; j ++) {
        vector<int> s, t;
        for (int i = 1; i <= N; i ++) {
            if (!f[i][j]) {
                s.push_back(i);
            }
        }
        for (int i = 1; i <= N; i ++) {
            if (f[i][j < 2 ? j + 1 : 0]) {
                t.push_back(i);
            }
        }
        for (int i: s) {
            int ii = t[Rand() % (int)t.size()];
            g[i][j] = ii;
        }
    }
    return true;
}

int main(int argc, char* argv[]) {
    int sid = atoi(argv[1]);

    if (scanf("%d", &T) != 1 || T < 1 || T > 1e5) {
        quitf("read T failed");
    }
    for (int tid = 1; tid <= T; tid ++) {
        if (scanf("%d", &N) != 1 || N < 1 || N > 1e5) {
            sprintf(buf, "tid=%d, read N failed", tid);
            quitf(buf);
        }
        if (sid == 1 && N != 3) {
            quitf("sid=1, but N != 3\n");
        }
        for (int i = 1; i <= N; i ++) {
            for (int j = 0; j < 3; j ++) {
                if (scanf("%d", &f[i][j]) != 1 || f[i][j] < 0 || f[i][j] > N * 3) {
                    sprintf(buf, "tid=%d, read f[%d][%d] failed", tid, i, j);
                    quitf(buf);
                }
                if (sid == 2 && f[i][j] == 0) {
                    quitf("sid=2, but f[i][j] == 0");
                }
            }
        }
        if (solve()) {
            printf("Yes\n");
            for (int i = 1; i <= N; i ++) {
                printf("%d %d %d\n", g[i][0], g[i][1], g[i][2]);
            }
        } else {
            if (sid == 3) {
                quitf("sid=3, but answer is 'No'");
            }
            printf("No\n");
        }
        for (int i = 1; i <= N; i ++) {
            p[i][0].clear();
            p[i][1].clear();
            p[i][2].clear();
        }
        fflush(stdout);
    }
    if (scanf("%s", buf) != -1) {
        quitf("extra input");
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}