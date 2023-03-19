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

const int MAX_N = 20 + 5;
const int MAX_2N = 1 << 20 | 5;

int N, M;
int e[MAX_N], go[MAX_N], vis[MAX_N];
int f[MAX_2N], g[MAX_2N];

bool solve() {
    for (int s = 1, x = 0; s < 1 << N; s ++) {
        x += s == 1 << x + 1;
        f[s] = f[s ^ 1 << x] | e[x] | 1 << x;
    }
    for (int u = N - 1; u >= 1; u --) {
        g[1 << u] |= 1 << u;
        for (int s = 1 << u; s < 1 << u + 1; s ++) {
            for (int x = 0; x <= u; x ++) {
                if ((s >> x & 1) && (g[s] >> x & 1)) {
                    if (x != u && (e[x] >> u & 1) && (f[s] == (1 << N) - 1)) {
                        return true;
                    }
                    for (int y = 0; y < u; y ++) {
                        if ((~s >> y & 1) && (e[x] >> y & 1)) {
                            g[s | 1 << y] |= 1 << y;
                        }
                    }
                }
            }
        }
    }
    return false;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        int x, y;
        fscanf(fin, "%d%d", &x, &y);
        x --, y --;
        e[x] |= 1 << y;
        e[y] |= 1 << x;
    }

    if (!solve()) {
        if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "No")) {
            quitf(0, "wrong answer, expect No");
        }
    } else {
        if (fscanf(fout, "%s", buf) != 1 || strcmp(buf, "Yes")) {
            quitf(0, "wrong answer, expect Yes");
        }
        for (int i = 0; i < N; i ++) {
            if (fscanf(fout, "%d", &go[i]) != 1 || go[i] < 1 || go[i] > N) {
                quitf(0, "read go[i] failed");
            }
            go[i] --;
            if (~e[i] >> go[i] & 1) {
                sprintf(buf, "wrong answer, a(%d)=%d not directly connected", i + 1, go[i] + 1);
                quitf(0, buf);
            }
        }
        for (int u = 0; u < N; u ++) {
            int v = u, s = e[u] | 1 << u;
            for (int i = 0; i < N; i ++) {
                v = go[v];
                s |= e[v] | 1 << v;
            }
            if (s != (1 << N) - 1) {
                for (int v = 0; v < N; v ++) {
                    if (~s >> v & 1) {
                        sprintf(buf, "wrong answer, u=%d,v=%d", u, v);
                        quitf(0, buf);
                    }
                }
                quitf(0, "spj error");
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}