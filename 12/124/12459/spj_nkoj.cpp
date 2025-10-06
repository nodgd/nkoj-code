#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    printf("%s\n", rep);
    exit(0);
}

typedef long long i64;
const int MAX_N = 100000 + 5;
const int V = 50000;

int N, u[MAX_N];
i64 C[2], c[V + 5][2];
i64 E, E_la;

void apio_get(int v, i64 res[2]) {
    for (int j = v; j >= 1; j-= j & -j) {
        res[0] += c[j][0], res[1] += c[j][1];
    }
}
void apio_add(int v, int d) {
    v ++;
    i64 cl[2] = {}, cr[2] = {}, dE = 0;
    if (d == -1) {
        for (int j = v; j <= V; j += j & -j) {
            c[j][0] -= 1, c[j][1] -= v;
        }
        C[0] -= 1, C[1] -= v;
    }
    if (v > V / 2) {
        apio_get(v - V / 2, cl);
        apio_get(v, cr);
        dE += cl[1] + cl[0] * (V - v);
        dE += (cr[0] - cl[0]) * v - (cr[1] - cl[1]);
        dE += (C[1] - cr[1]) - (C[0] - cr[0]) * v;
    } else {
        apio_get(v, cl);
        apio_get(v + V / 2, cr);
        dE += cl[0] * v - cl[1];
        dE += (cr[1] - cl[1]) - (cr[0] - cl[0]) * v;
        dE += (C[0] - cr[0]) * (v + V) - (C[1] - cr[1]);
    }
    E += dE * d;
    if (d == 1) {
        for (int j = v; j <= V; j += j & -j) {
            c[j][0] += 1, c[j][1] += v;
        }
        C[0] += 1, C[1] += v;
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    fscanf(fin, "%d", &N);
    for (int i = 0; i < N; i ++) {
        fscanf(fin, "%d", &u[i]);
        apio_add(u[i], 1);
    }

    int sum_ts = 0;
    while (1) {
        if (fscanf(fout, "%s", buf) != 1) {
            quitf(0, "read 'rotate' or 'energy' failed");
        }
        if (strcmp(buf, "rotate") == 0) {
            E_la = E;
            int ts, x;
            if (fscanf(fout, "%d", &ts) != 1 || ts < 0 || ts > N) {
                quitf(0, "read tsize failed");
            }
            sum_ts += ts;
            if (sum_ts > 2000000) {
                quitf(0, "too many rotations");
            }
            vector<int> t(ts, 0);
            for (int &y: t) {
                if (fscanf(fout, "%d", &y) != 1 || y < 0 || y >= N) {
                    quitf(0, "read t[i] failed");
                }
            }
            sort(t.begin(), t.end());
            if (fscanf(fout, "%d", &x) != 1 || x < 0 || x >= 50000) {
                quitf(0, "read x failed");
            }
            for (int i = 0; i < ts; i ++) {
                if (i && t[i] == t[i - 1]) {
                    quitf(0, "t not unique");
                }
                apio_add(u[t[i]], -1);
                u[t[i]] = (u[t[i]] + x) % V;
                apio_add(u[t[i]], 1);
            }
            if (E < E_la) {
                quitf(0, "energy decreased");
            }
        } else {
            i64 ans = 0;
            if (fscanf(fout, "%lld", &ans) != 1) {
                quitf(0, "read final energy failed");
            }
            if (ans != E) {
                quitf(0, "energy_output != energy_simulate");
            }
            E = (N >> 1) * (N + 1ll >> 1) * (V >> 1);
            if (ans != E) {
                quitf(0, "energy != best");
            }
            break;
        }
    }
    if (fscanf(fout, "%*s") != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}