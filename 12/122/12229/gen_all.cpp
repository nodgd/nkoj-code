#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12229);
int pid;
char fn[1000];

struct SmallGraph {
    int n;
    vector<pair<int,int>> edge;

    void rand(int n_) {
        n = n_, edge.clear();
        int m = Rand() % (n * (n - 1) / 2 - (n - 1) + 1) + (n - 1);
        int es[20] = {};
        for (int i = 0; i < m; i ++) {
            int x, y;
            if (i < n - 2) {
                y = i + 1;
                x = Rand() % y;
            } else {
                do {
                    x = Rand() % n;
                    y = Rand() % n;
                } while (x >= y || (es[x] >> y) & 1);
            }
            es[x] |= 1 << y;
            edge.push_back(make_pair(x, y));
        }
    }
    int hash() {
        const int P = 998244353, B = 29;
        int es[20] = {}, f[20], g[20] = {}, p[20], ans = 0;
        for (int i = 0; i < n; i ++) {
            f[i] = 1, p[i] = i;
        }
        for (auto e: edge) {
            es[e.first] |= 1 << e.second;
            es[e.second] |= 1 << e.first;
        }
        for (int k = 0; k < n; k ++) {
            sort(p, p + n, [&] (int i, int j) { return f[i] < f[j]; });
            for (int i = 0; i < n; i ++) {
                for (int x = p[i], y = 0; y < n; y ++) {
                    if (es[x] >> y & 1) {
                        g[y] = (1ll * g[y] * B + f[x]) % P;
                    }
                }
            }
            for (int i = 0; i < n; i ++) {
                f[i] = g[i], g[i] = 0;
            }
        }
        sort(p, p + n, [&] (int i, int j) { return f[i] < f[j]; });
        for (int i = 0; i < n; i ++) {
            ans = (1ll * ans * B + f[p[i]]) % P;
        }
        return ans;
    }
};

void gen_small() {

    vector<SmallGraph> vg;

    auto gen_n = [&] (int n, int q) {
        set<int> hs;
        for (SmallGraph g; q --; ) {
            g.rand(n);
            int h = g.hash();
            if (!hs.count(h)) {
                vg.push_back(g);
                hs.insert(h);
                // printf("g.n=%d, g.m=%d, g.hash=%d\n", g.n, (int)g.edge.size(), h);
            }
        }
    };
    gen_n(2, 1);
    gen_n(3, 5);
    gen_n(4, 10);
    gen_n(5, 100);
    gen_n(6, 10000);
    gen_n(7, 10000);
    gen_n(8, 10000);
    gen_n(9, 10000);
    gen_n(10, 10000);
    gen_n(15, 20000);
    gen_n(20, 20000);
    reverse(vg.begin(), vg.end());

    fprintf(stderr, "vg.size=%d\n", (int)vg.size());
    while (vg.size()) {
        sprintf(fn, "data/%d.in", ++ pid);
        FILE *fin = fopen(fn, "w");

        int l = vg.size(), sn = 0, sm = 0;
        for (; l >= 0; l --) {
            auto &g = vg[l - 1];
            if (sn + g.n > 2e5) break;
            if (sm + g.edge.size() > 2e5) break;
            sn += g.n;
            sm += g.edge.size();
        }
        fprintf(fin, "%d\n", (int)vg.size() - l);
        for (; vg.size() > l; vg.pop_back()) {
            auto &g = vg.back();
            fprintf(fin, "%d %d\n", g.n, (int)g.edge.size());
            for (auto e: g.edge) {
                fprintf(fin, "%d %d\n", e.first + 1, e.second + 1);
            }
            fprintf(fin, "\n");
        }

        fclose(fin);
        sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
        system(fn);
    }
}

void gen_one(int N_, int Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");

    int T = 1, N;
    vector<pair<int,int>> edge;
    if (Ty == 1) {
        N = 2e5;
        for (int i = 2; i <= N; i ++) {
            int j = Rand() % (i - 1) + 1;
            edge.push_back(make_pair(i, j));
        }
    } else if (Ty % 10 == 2) {
        N = 2e5;
        for (int i = 1; i <= N / 2; i ++) {
            int j = i > 1 ? i - 1 : N / 2;
            edge.push_back(make_pair(i, j));
            edge.push_back(make_pair(i, i + N / 2));
        }
        if (Ty == 12) {
            N --;
            edge.pop_back();
        }
    } else if (Ty % 10 == 3) {
        int n = N = 70000;
        for (int i = 1; i < n; i += 3) {
            edge.push_back(make_pair(i, i + 1));
            edge.push_back(make_pair(i, i + 2));
            edge.push_back(make_pair(i + 3, i + 1));
            edge.push_back(make_pair(i + 3, i + 2));
        }
        for (; (Ty == 13 || N < n * 2) && edge.size() < 2e5;) {
            int i = ++ N;
            int j = i <= n * 2 ? i - n : Rand() % n + 1;
            edge.push_back(make_pair(i, j));
        }
    }
    fprintf(fin, "%d\n", T);
    int M = edge.size();
    fprintf(fin, "%d %d\n", N, M);
    for (auto e: edge) {
        fprintf(fin, "%d %d\n", e.first, e.second);
    }

    fclose(fin);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_small();
    gen_one(2e5, 1);
    gen_one(2e5, 2);
    gen_one(2e5, 12);
    gen_one(2e5, 3);
    gen_one(2e5, 13);
}