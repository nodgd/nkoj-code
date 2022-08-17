#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x95b);
int sid, pid;
char fn[100];

const int MAX_N = 500000 + 5;

int N, Q, K, B;
int fath[MAX_N];
vector<pair<int,int>> que[MAX_N];

void gen_write() {
    sprintf(fn, "data/%d-%d.%s", sid, ++ pid, sid <= 3 ? "in" : "txt");
    FILE *f = fopen(fn, "w");

    int lim = sid == 1 ? 2000 : sid == 2 ? 100000 : 500000;
    long long sk = 0;

    assert(1 <= N && N <= lim);
    assert(1 <= Q && Q <= lim);
    fprintf(f, "%d %d %d\n", N, Q, B);
    for (int i = 2; i <= N; i ++) {
        fprintf(f, "%d %d\n", fath[i], i);
    }
    for (int i = 1; i <= Q; i ++) {
        auto &qi = que[i];
        int k = qi.size();
        sk += k;
        assert(1 <= k && k <= lim);
        assert(1 <= sk && sk <= lim);

        fprintf(f, "%d\n", k);
        int la = 0;
        for (int j = 0; j < k; j ++) {
            int l = qi[j].first, r = qi[j].second;
            assert(la < l);
            assert(l <= r);
            la = r;
            fprintf(f, "%d %d%c", qi[j].first, qi[j].second, j + 1 < k ? ' ' : '\n');
        }
        assert(la <= N);
        vector<pair<int,int>>().swap(qi);
    }
    assert(sk <= lim);
    fclose(f);

    if (B == 0) {
        sprintf(fn, "std.exe < data/%d-%d.in > data/%d-%d.out", sid, pid, sid, pid);
        system(fn);
    }
}

void gen(int N_, int B_, string tr, string qu) {
    N = K = N_, B = B_;

    static int p[MAX_N];
    for (int i = 1; i <= N; i ++) {
        p[i] = i;
    }
    shuffle(p + 2, p + 1 + N, Rand);
    if (tr == "line") {
        for (int i = 2; i <= N; i ++) {
            fath[p[i]] = p[i - 1];
        }
    } else if (tr == "star") {
        for (int i = 2; i <= N; i ++) {
            fath[p[i]] = p[1];
        }
    } else if (tr == "random") {
        for (int i = 2; i <= N; i ++) {
            int j = Rand() % (i - 1) + 1;
            fath[p[i]] = p[j];
        }
    } else if (tr == "binary") {
        for (int i = 2; i <= N; i ++) {
            fath[p[i]] = p[i >> 1];
        }
    } else if (tr == "12345") {
        for (int i = 2, j = 1; i <= N; ) {
            int n = Rand() % 5 + 1;
            n = min(n, N - i + 1);
            for (int ii = i; ii < i + n; ii ++) {
                fath[p[ii]] = p[j];
            }
            j = i + Rand() % n;
            i += n;
        }
    }

    static int qk[MAX_N], qp[MAX_N], vis[MAX_N];
    if (qu == "normal") {
        Q = K / 5;
        for (int i = 1; i <= Q; i ++) {
            qk[i] = 1;
        }
        for (int i = Q + 1; i <= K; i ++) {
            int j = Rand() % Q + 1;
            if (Rand() & 1) {
                for (j = 1; Rand() % 4 < 3; j ++);
            }
            qk[j] ++;
        }
        for (int i = 1; i <= N; i ++) {
            vis[i] = 0;
        }
        for (int i = 1; i <= Q; i ++) {
            auto &qi = que[i];
            for (int j = 1; j <= qk[i]; j ++) {
                do {
                    qp[j] = Rand() % N + 1;
                } while (vis[qp[j]] == i);
                vis[qp[j]] = i;
            }
            sort(qp + 1, qp + 1 + qk[i]);
            qp[qk[i] + 1] = N + 1;
            for (int j = 1; j <= qk[i]; j ++) {
                int l = qp[j], r;
                if (Rand() % 3 == 0) {
                    r = Rand() % (qp[j + 1] - qp[j]) + qp[j];
                } else {
                    for (r = l; r + 1 < qp[j + 1] && Rand() % 3 > 0; r ++);
                }
                qi.push_back(make_pair(l, r));
            }
        }
    } else if (qu == "large") {
        Q = 5;
        for (int i = 1; i <= N; i ++) {
            vis[i] = Rand() % Q + 1;
        }
        for (int i = 1; i <= Q; i ++) {
            auto &qi = que[i];
            for (int j = 1; j <= N; j ++) {
                if (vis[j] == i) {
                    qi.push_back(make_pair(j, j));
                }
            }
        }
    } else if (qu == "lot") {
        Q = K;
        for (int i = 1; i <= Q; i ++) {
            int t = Rand() % 3, l, r;
            if (t == 0) {
                l = Rand() % N + 1;
                r = Rand() % N + 1;
                if (l > r) swap(l, r);
            } else if (t == 1) {
                do {
                    l = Rand() % N + 1;
                    r = l + Rand() % 300;
                } while (r > N);
            } else {
                do {
                    l = Rand() % N + 1;
                    r = l + Rand() % 5;
                } while (r > N);
            }
            que[i].push_back(make_pair(l, r));
        }
    }
    gen_write();
}

int main() {
    system("rm data/*");
    int n = 2000;

    sid = 1, pid = 0;
    gen(n, 0, "line", "normal");
    gen(n, 0, "line", "lot");
    gen(n, 0, "star", "normal");
    gen(n, 0, "star", "lot");
    gen(n, 0, "random", "normal");
    gen(n, 0, "12345", "normal");
    gen(n, 0, "12345", "large");
    gen(n, 0, "12345", "lot");

    sid = 2, pid = 0;
    n = 100000;
    gen(n, 0, "line", "normal");
    gen(n, 0, "star", "normal");
    gen(n, 0, "random", "normal");
    gen(n, 0, "12345", "normal");
    gen(n, 0, "12345", "large");
    gen(n, 0, "12345", "lot");

    sid = 3, pid = 0;
    n = 500000;
    gen(n, 0, "line", "normal");
    gen(n, 0, "random", "normal");
    gen(n, 0, "12345", "normal");

    sid = 4, pid = 0;
    n = 500000;
    gen(n, 1, "12345", "normal");
    return 0;
}