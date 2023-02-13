#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x101cc);
int pid;
char fn[1000];

typedef long long i64;
const int MAX_N = 200000 + 5;

int N, Q;
int fath[MAX_N], dis[MAX_N], p[MAX_N];
pair<int,int> e[MAX_N];

void gen_sample(int N_, i64 K, string fname) {
    sprintf(fn, "data/%s.in", fname.c_str());
    FILE *f = fopen(fn, "w");

    N = Q = N_;
    fprintf(f, "%d\n", N);
    for (int i = 2; i <= N; i ++) {
        int j = Rand() % (i - 1) + 1;
        fprintf(f, "%d %d\n", j, i);
    }
    fprintf(f, "%d\n", Q);
    set<i64> sk;
    for (int i = 1; i <= Q; i ++) {
        i64 k;
        do {
            k = Rand() % (K + 1);
        } while (sk.count(k));
        sk.insert(k);
        fprintf(f, "%lld%c", k, i < Q ? ' ' : '\n');
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%s.in > data/%s.out", fname.c_str(), fname.c_str());
    system(fn);
}

void gen_one(int N_, i64 K, int ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = Q = N_;
    if (pid == 4 || pid == 7 || pid == 16) {
        N -= Rand() % 3;
    }
    if (pid == 5 || pid == 8 || pid == 17) {
        Q -= Rand() % 3;
    }
    fprintf(f, "%d\n", N);
    int D = 0;
    if (ty == 1) {
        int d = Rand() % 4 + 2;
        if (N <= 10) d = 3;
        int n = (N - 1) / d;
        dis[1] = 0;
        for (int k = 0; k < d; k ++) {
            int l = k * n + 2, r = (k + 1) * n + 1;
            int m = l + r + 1 >> 1;
            fath[l] = 1, dis[l] = 1;
            for (int i = l + 1; i <= m; i ++) {
                fath[i] = i - 1;
                dis[i] = dis[i - 1] + 1;
            }
            D = dis[m];
            for (int i = m + 1; i <= r; i ++) {
                do {
                    fath[i] = Rand() % (i - l) + l;
                } while (dis[fath[i]] >= D);
                dis[i] = dis[fath[i]] + 1;
            }
        }
        for (int i = d * n + 2; i <= N; i ++) {
            do {
                fath[i] = Rand() % (i - 1) + 1;
            } while (dis[fath[i]] >= D);
            dis[i] = dis[fath[i]] + 1;
        }
    } else if (ty == 2) {
        fath[2] = 1;
        dis[1] = dis[2] = 0;
        D = (N - 2) / 4;
        for (int i = 1; i <= D; i ++) {
            fath[i * 2 + 1] = i * 2 - 1;
            fath[i * 2 + 2] = i * 2;
            dis[i * 2 + 1] = dis[i * 2] = i;
        }
        for (int i = D * 2 + 3; i <= N; i ++) {
            do {
                fath[i] = Rand() % (i - 1) + 1;
            } while (dis[fath[i]] >= D);
            dis[i] = dis[fath[i]] + 1;
        }
    } else if (ty == 3) {
        for (int i = 2; i <= N; i ++) {
            fath[i] = i - 1;
            if (i > N * 0.25) fath[i] = i - 1 - Rand() % 10;
            if (i > N * 0.50) fath[i] = N * 0.25;
            if (i > N * 0.75) fath[i] = Rand() % (i - 1) + 1;
            fath[i] = max(1, fath[i]);
            fath[i] = min(i - 1, fath[i]);
        }
        D = N * 0.25;
    } else if (ty == 4) {
        for (int i = 2; i <= N; i ++) {
            fath[i] = i - 1;
        }
        D = N / 2;
    } else if (ty == 5) {
        for (int i = 2; i <= N; i ++) {
            fath[i] = 1;
        }
        D = 1;
    } else if (ty == 6) {
        for (int i = 2; i <= N; i ++) {
            fath[i] = Rand() % (i - 1) + 1;
        }
        D = 50;
    }
    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 1, p + 1 + N, Rand);
    for (int i = 2; i <= N; i ++) {
        e[i - 1] = make_pair(fath[i], i);
    }
    shuffle(e + 1, e + N, Rand);
    for (int i = 1; i < N; i ++) {
        int x = p[e[i].first];
        int y = p[e[i].second];
        if (Rand() & 1) swap(x, y);
        fprintf(f, "%d %d\n", x, y);
    }
    fprintf(f, "%d\n", Q);
    set<i64> sk;
    for (int i = 1; i <= Q; i ++) {
        i64 k;
        if (i <= 3) {
            k = i - 1;
        } else if (i <= 6) {
            k = K - (6 - i);
        } else if (i % 10 == 0) {
            do {
                k = Rand() % N + 1;
            } while (sk.count(k));
        } else if (i % 2 == 1) {
            do {
                k = Rand() % (1ll * N * D) + 1;
            } while (sk.count(k));
        } else {
            do {
                k = Rand() % (K + 1);
            } while (sk.count(k));
        }
        sk.insert(k);
        fprintf(f, "%lld%c", k, i < Q ? ' ' : '\n');
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_sample(3000, 3e6, "ex_3");
    gen_sample(200000, 1e18, "ex_4");

    gen_one(10, 3e6, 1);
    gen_one(10, 3e6, 2);
    gen_one(10, 3e6, 3);

    gen_one(200, 3e6, 1);
    gen_one(200, 3e6, 2);
    gen_one(200, 3e6, 3);
    
    gen_one(3000, 3e6, 1);
    gen_one(3000, 3e6, 2);
    gen_one(3000, 3e6, 3);

    gen_one(2e5, 1e18, 4);
    gen_one(2e5, 1e18, 5);
    gen_one(2e5, 1e18, 6);
    gen_one(2e5, 1e18, 6);
    gen_one(2e5, 1e18, 6);
    gen_one(2e5, 1e18, 6);

    gen_one(2e5, 1e18, 3);
    gen_one(2e5, 1e18, 2);
    gen_one(2e5, 1e18, 1);
    gen_one(2e5, 1e18, 2);
    gen_one(2e5, 1e18, 1);
}