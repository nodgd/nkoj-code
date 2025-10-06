#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12217);
int sid, pid;
char fn[1000];

void gen_one() {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *fin = fopen(fn, "w");

    int T = 50;
    int NM = 900;
    if (sid == 1) NM = 10;
    if (sid == 2) NM = 20;
    int W = 500;
    int Kmax = 100;
    if (sid == 4) Kmax = 0;

    fprintf(fin, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int N, M;
        if (sid == 1 || sid == 2) {
            int n[5], l = 2, r = min(30, NM / 2);
            for (int i = 0; i < 5; i ++) {
                n[i] = Rand() % (r - l + 1) + l;
            }
            sort(n, n + 5);
            N = n[2];
            M = NM / N;
            M = min(M, 30);
        } else {
            N = M = sid == 5 ? 10 : 30;
            for (; N > 2 && Rand() % 3 == 0; N --);
            for (; M > 2 && Rand() % 3 == 0; M --);
        }
        fprintf(stderr, "tid=%d, N=%d,M=%d\n", tid, N, M);

        static int mp[1 << 10], md[1 << 10], d[1 << 10], f[1 << 10];
        const int du[4] = {1, -32, -1, 32};
        memset(mp, -1, sizeof(mp));
        memset(md, -1, sizeof(md));
        for (int x = 1; x <= N; x ++) {
            for (int y = 1; y <= M; y ++) {
                int u = x << 5 | y;
                mp[u] = 0;
            }
        }
        int cnt = 0, t = 0;
        for (int rid = 1; rid <= 1e4 && cnt < Kmax; rid ++) {
            memset(d, 0, sizeof(d));
            memset(f, 0, sizeof(f));
            for (int x = 1; x <= N; x ++) {
                for (int y = 1; y <= M; y ++) {
                    int u = x << 5 | y, v, d_, nx, ny;
                    if (mp[u]) continue;
                    d_ = Rand() & 2 | x + y & 1;
                    v = u + du[d_];
                    if (mp[v]) v = u + du[d_ ^= 2];
                    d[u] = d_;
                    f[v] ++;
                }
            }

            for (int x = 1; x <= N; x ++) {
                for (int y = 1; y <= M; y ++) {
                    int u = x << 5 | y, v;
                    for (; !mp[u] && !f[u] && d[u] >= 0; u = v) {
                        v = u + du[d[u]];
                        d[u] = -1, f[v] --;
                    }
                }
            }
            for (int x = 1; x <= N; x ++) {
                for (int y = 1; y <= M; y ++) {
                    int u = x << 5 | y, v, c = 0;
                    if (!f[u]) continue;
                    for (v = u; c ++, (v = v + du[d[v]]) != u; );
                    t += c > 4;
                    if (c == 4 && t / 12 < (N / 4) * (M / 4) / 2 && rid <= 1e5) {
                        for (v = u; f[v] = 0, (v = v + du[d[v]]) != u; );
                    }
                }
            }

            for (int x = 1; x <= N; x ++) {
                for (int y = 1; y <= M; y ++) {
                    int u = x << 5 | y;
                    if (mp[u]) continue;
                    if (f[u]) {
                        cnt ++;
                        mp[u] = rid;
                        md[u] = d[u];
                    }
                }
            }
        }
        fprintf(stderr, "sid=%d,pid=%d,tid=%d,  N=%d,M=%d,cnt=%d\n", sid, pid, tid, N, M, cnt);
        for (int x = 1; x <= N; x ++) {
            for (int y = 1; y <= M; y ++) {
                int u = x << 5 | y;
                fprintf(stderr, "%6d ", mp[u]);
            }
            fprintf(stderr, "\n");
        }

        vector<int> S;
        for (int x = 1; x <= N; x ++) {
            for (int y = 1; y <= M; y ++) {
                if (mp[x << 5 | y]) {
                    S.push_back(x << 5 | y);
                }
            }
        }
        int K = S.size();
        K = min(K, Kmax);
        shuffle(S.begin(), S.end(), Rand);


        fprintf(fin, "%d %d\n", N, M);
        for (int x = 1; x <= N; x ++) {
            for (int y = 1; y < M; y ++) {
                int w = Rand() % (W << 1 + 1) - W, ww;
                int u = x << 5 | y;
                if (md[u] == 0 || md[u + 1] == 2) {
                    ww = Rand() % (W << 1 + 1) - W;
                    w = max(w, w);
                    ww = Rand() % (W << 1 + 1) - W;
                    w = max(w, w);
                }
                if (sid == 3) w = 0;
                fprintf(fin, "%d%c", w, y + 1 < M ? ' ' : '\n');
            }
        }
        for (int x = 1; x < N; x ++) {
            for (int y = 1; y <= M; y ++) {
                int w = Rand() % (W << 1 + 1) - W, ww;
                int u = x << 5 | y;
                if (md[u] == 3 || md[u + 32] == 1) {
                    ww = Rand() % (W << 1 + 1) - W;
                    w = max(w, w);
                    ww = Rand() % (W << 1 + 1) - W;
                    w = max(w, w);
                }
                if (sid == 3) w = 0;
                fprintf(fin, "%d%c", w, y < M ? ' ' : '\n');
            }
        }
        fprintf(fin, "%d\n", K);
        for (int i = 0; i < K; i ++) {
            fprintf(fin, "%d %d\n", S[i] >> 5, S[i] & 31);
        }
        fprintf(fin, "\n");
    }

    fclose(fin);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one();

    sid = 2, pid = 0;
    gen_one();

    sid = 3, pid = 0;
    gen_one();

    sid = 4, pid = 0;
    gen_one();

    sid = 5, pid = 0;
    gen_one();

    sid = 6, pid = 0;
    gen_one();

    return 0;
}