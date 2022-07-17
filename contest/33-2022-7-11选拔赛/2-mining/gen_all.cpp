#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x00001d);
int pid;
char fn[1000];

const int MAX_N = 200 + 5;
const int MAX_M = 20000 + 5;

int T, N, M, Z;
struct Edge {
    int x, y, z;
    vector<int> p;
} e[MAX_M];

void gen_one_random(bool on_vertex, bool only_one, bool dense) {
    set<int> es;
    for (int i = 1; i <= M; i ++) {
        int x, y;
        if (i < N) {
            x = i + 1;
            y = i - 1 - Rand() % 10;
            y = max(y, 1);
        } else {
            do {
                x = Rand() % N + 1;
                y = Rand() % N + 1;
            } while (x == y || es.count(x << 10 | y));
        }
        es.insert(x << 10 | y);
        es.insert(y << 10 | x);
        if (Rand() & 1) {
            swap(x, y);
        }
        e[i].x = x;
        e[i].y = y;
        e[i].z = Rand() % (Z + 1);
        e[i].p.clear();
    }
    shuffle(e + 1, e + 1 + M, Rand);
    if (on_vertex) {
        static int d[MAX_N];
        for (int i = 1; i <= N; i ++) {
            d[i] = 0;
        }
        int cnt = Rand() % N + 1;
        for (int i = 1; i <= cnt; i ++) {
            int x;
            do {
                x = Rand() % N + 1;
            } while (d[x]);
            d[x] = 1;
        }
        for (int i = 1; i <= M; i ++) {
            if (d[e[i].x]) {
                e[i].p.push_back(0);
            }
            if (d[e[i].y]) {
                e[i].p.push_back(e[i].z);
            }
        }
    } else {
        int P = Rand() % 100000 + 1;
        if (pid == 1) P = Rand() % 10 + 1;
        if (only_one) P = 1;
        static long long sz[MAX_M];
        int m = M;
        if (dense) m = max(1, M / 20);
        sz[0] = 0;
        for (int i = 1; i <= m; i ++) {
            sz[i] = sz[i - 1] + e[i].z + 1;
        }
        for (int k = 1; k <= P; k ++) {
            long long pz = Rand() % sz[m];
            int i = upper_bound(sz + 1, sz + 1 + m, pz) - sz;
            assert(1 <= i && i <= m);
            pz -= sz[i - 1];
            assert(0 <= pz && pz <= e[i].z);
            e[i].p.push_back(pz);
        }
    }
}
void gen_one_write(FILE *f) {
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        int pn = e[i].p.size();
        assert(1 <= e[i].x && e[i].x <= N);
        assert(1 <= e[i].y && e[i].y <= N);
        assert(0 <= e[i].z && e[i].z <= 1e6);
        fprintf(f, "%d %d %d %d", e[i].x, e[i].y, e[i].z, pn);
        for (int p: e[i].p) {
            assert(0 <= p && p <= e[i].z);
            fprintf(f, " %d", p);
        }
        fprintf(f, "\n");
    }
}

void gen() {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    T = 5;
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        fprintf(f, "\n");
        N = pid == 1 ? 3 :
            7 <= pid && pid <= 8 ?  20 :
            200;
        M = pid == 1 ? 3 - (tid == 1 || tid == 3) :
            2 <= pid && pid <= 4 ? N - 1 :
            Rand() % (N * (N - 1) / 2 - (N - 1) + 1) + (N - 1);
        bool on_vertex = 5 <= pid && pid <= 6;
        bool only_one = pid == 2;
        bool dense = tid == 4;
        Z = 1e6;
        if (tid == 2) Z = 1e5;
        gen_one_random(on_vertex, only_one, dense);
        if (tid == 2) {
            int i;
            do {
                i = Rand() % M + 1;
            } while (e[i].p.size() == 0);
            int t = e[i].z + 1 >> 1;
            int dz = 1e6 - Z;
            e[i].z += dz;
            for (int &p: e[i].p) {
                if (p >= t) {
                    p += dz;
                }
            }
        }
        gen_one_write(f);
    }
}

int main() {
    for (int i = 1; i <= 10; i ++) {
        gen();
    }
    return 0;
}