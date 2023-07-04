#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

const int MAX_N = 1000 + 5;
const int MAX_M = 2600 + 5;

int N, K, W0, W;
int E, elast[MAX_N], ey[MAX_M], enext[MAX_M];
int dis[MAX_N], q[MAX_N], qh, qt;

void read_edge(FILE *&f) {
    int x, y;
    if (fscanf(f, "%d%d", &x, &y) != 2 || 
        x < 1 || x > N || y < 1 || y > N) {
        quitf(0, "read edge failed");
    }
    ey[++ E] = y, enext[E] = elast[x], elast[x] = E;
    ey[++ E] = x, enext[E] = elast[y], elast[y] = E;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d%d%d", &N, &K, &W0);
    for (int i = 1; i < N; i ++) {
        read_edge(fin);
    }
    for (int i = 1; i <= K; i ++) {
        read_edge(fout);
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }

    W = 0;
    for (int s = 1; s <= N; s ++) {
        for (int i = 1; i <= N; i ++) {
            dis[i] = MAX_N;
        }
        dis[s] = 0;
        q[qh = 1] = s, qt = 2;
        while (qh != qt) {
            int u = q[qh ++];
            for (int j = elast[u], v; j; j = enext[j]) {
                if (dis[v = ey[j]] > dis[u] + 1) {
                    dis[v] = dis[u] + 1;
                    q[qt ++] = v;
                }
            }
        }
        for (int i = s + 1; i <= N; i ++) {
            W += dis[i];
        }
    }

    double S = 1.0 - 1.0 * W / W0;
    S = min(1.0, pow(20.0, S));
    if (N == 20) {
        S = round(S * 10) / 10;
    } else {
        S = round(S * 18) / 18;
    }
    quitf(S, "ok");
    return 0;
}