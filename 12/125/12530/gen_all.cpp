#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12530);
int pid;
char fn[1000];

const int MAX_N = 200000 + 5;

void gen_one(int N, string Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");

    int K = min(N, 400);
    vector<pair<int,int>> edge;
    if (Ty == "id") {
        for (int i = 1; i < N; i ++) {
            edge.push_back(make_pair(i, i + 1));
        }
    } else if (Ty == "swap") {
        static int p[MAX_N];
        for (int i = 1; i <= N; i ++) p[i] = i;
        for (int i = 1; i * i <= N * 20; i ++) {
            int j = Rand() % (N - 1) + 1;
            swap(p[j], p[j + 1]);
        }
        for (int i = 1; i < N; i ++) {
            edge.push_back(make_pair(p[i], p[i + 1]));
        }
    } else if (Ty == "shuffle") {
        static int p[MAX_N];
        for (int i = 1; i <= N; i ++) p[i] = i;
        shuffle(p + 1, p + 1 + N, Rand);
        for (int i = 1; i < N; i ++) {
            edge.push_back(make_pair(p[i], p[i + 1]));
        }
    } else {
        assert(Ty.size() > 4);
        int C;
        sscanf(Ty.substr(4).c_str(), "%d", &C);
        function<void(int,int)> gen_conq = [&] (int l, int r) {
            if (r - l + 1 < 3) {
                for (int i = l; i < r; i ++) {
                    edge.push_back(make_pair(i, i + 1));
                }
            } else {
                int k = Rand() % (C - 2) + 3, m[35] = {}, p[35] = {};
                static int vis[MAX_N], vis_;
                k = min(k, r - l + 1);
                while (1) {
                    vis_ ++;
                    // fprintf(stderr, "C=%d,k=%d,l=%d,r=%d   vis_=%d\n", C, k, l, r, vis_);
                    for (int i = 1; i < k; i ++) {
                        do {
                            m[i] = Rand() % (r - l) + l;
                        } while (vis[m[i]] == vis_);
                        vis[m[i]] = vis_;
                    }
                    sort(m + 1, m + k);
                    m[0] = l - 1, m[k] = r;
                    bool ok = 1;
                    for (int i = 1; i <= k && ok; i ++) {
                        ok &= m[i - 1] < m[i];
                    }
                    if (ok) break;
                }
                for (int i = 1; i <= k; i ++) {
                    gen_conq(m[i - 1] + 1, m[i]);
                    p[i] = i;
                }
                shuffle(p + 1, p + 1 + k, Rand);
                for (int i = 1; i < k; i ++) {
                    int x = m[i] - Rand() % (m[i] - m[i - 1]);
                    int y = m[i + 1] - Rand() % (m[i + 1] - m[i]);
                    edge.push_back(make_pair(x, y));
                }
            }
        };
        gen_conq(1, N);
    }

    assert(edge.size() == N - 1);
    shuffle(edge.begin(), edge.end(), Rand);
    fprintf(fin, "%d %d\n", N, K);
    for (auto e: edge) {
        fprintf(fin, "%d %d\n", e.first, e.second);
    }
    fclose(fin);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(20, "id");
    gen_one(20, "swap");
    gen_one(20, "shuffle");
    gen_one(20, "conq4");

    gen_one(2000, "swap");
    gen_one(2000, "shuffle");
    gen_one(2000, "conq4");
    gen_one(2000, "conq10");

    gen_one(200000, "id");
    gen_one(200000, "swap");
    gen_one(200000, "shuffle");
    gen_one(200000, "conq4");
    gen_one(200000, "conq10");
    gen_one(200000, "conq30");
}