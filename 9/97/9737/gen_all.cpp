#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x9737);
int pid;
char fn[1000];

const int MAX_N = 100000 + 5;

int N, M, V;
int a[MAX_N];
int n, b[MAX_N];


void gen_one(int N_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, M = N_;
    int P = 1e9;
    if (N > 10 && N < 1e5) {
        (pid & 1 ? N : M) -= Rand() % 8;
    }
    V = N;
    fprintf(f, "%d %d\n", N, M);
    n = 5;
    for (int i = 1; i <= n; i ++) {
        b[i] = Rand() % V + 1;
    }
    for (int i = 1; i <= N; i ++) {
        if (Rand() % 3 == 1) {
            int j = Rand() % n + 1;
            a[i] = b[j];
        } else {
            a[i] = Rand() % V + 1;
        }
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    int i1 = Rand() % M + 1;
    int i2 = Rand() % M + 1;
    for (int i = 1; i <= M; i ++) {
        int l = Rand() % N + 1;
        int r = Rand() % N + 1;
        int p = Rand() % P + 1;
        if (l > r) swap(l, r);
        if (i == i1) p = 1;
        if (i == i2) p = 1e9;
        fprintf(f, "%d %d %d\n", l, r, p);
    }
    fclose(f);
    
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

// 针对 2^(len-cnt[x]) 和 2^cnt[x] 卡二分快速幂
void gen_good(int N_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, M = N_, V = N;
    int P = 1e9;
    set<int> s;
    int n = 1;
    for (; n * (n + 1) / 2 <= N; n ++);
    n --;
    int m = N - n * (n + 1) / 2;
    int p = 0;
    int x = Rand() % N + 1;
    s.insert(x);
    for (int i = 1; i <= m >> 1; i ++) {
        a[++ p] = x;
    }
    for (int k = 1; k <= n; k ++) {
        int y;
        do {
            y = Rand() % N + 1;
        } while (s.count(y));
        s.insert(y);
        for (int i = 1; i <= k; i ++) {
            a[++ p] = y;
        }
    }
    for (; p < N;) {
        a[++ p] = x;
    }
    vector<pair<int,int>> q;
    for (int len = N; ; len --) {
        for (int i = 1; i <= N - len + 1; i ++) {
            q.push_back(make_pair(i, i + len - 1));
            if (q.size() == M) break;
        }
        if (q.size() == M) break;
    }
    shuffle(q.begin(), q.end(), Rand);
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    p = 1e9;
    for (int i = 0; i < M; i ++) {
        p -= Rand() % 20 + 1;
        fprintf(f, "%d %d %d\n", q[i].first, q[i].second, p);
    }
    fclose(f);
    
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}


void gen_bad(int N_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, M = N_, V = N;
    vector<int> c;
    for (int i = 1; N_; i ++) {
        i = min(i, N_);
        c.push_back(i);
        N_ -= i;
    }
    shuffle(c.begin(), c.end(), Rand);
    int n = 0;
    set<int> s;
    for (int x: c) {
        int y = Rand() % N + 1;
        do {
            y = Rand() % N + 1;
        } while (s.count(y));
        s.insert(y);
        for (int i = 1; i <= x; i ++) {
            a[++ n] = y;
        }
    }
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }



    n = sqrt(N);
    vector<int> pos;
    for (int i = 0; i <= n + 1; i ++) {
        for (int j = -2; j <= 2; j ++) {
            if (!j) continue;
            int p = i * n + j;
            if (p < 1 || p > N) continue;
            pos.push_back(p);
        }
    }
    n = pos.size();
    set<pair<int,int>> q;
    s.clear();
    for (int i = 1; i <= M; i ++) {
        int l, r, p;
        do {
            l = pos[Rand() % n];
            r = pos[Rand() % n];
            if (l > r) swap(l, r);
        } while (q.count(make_pair(l, r)));
        q.insert(make_pair(l, r));
        do {
            p = 1e9 - Rand() % 10000000;
        } while (s.count(p));
        fprintf(f, "%d %d %d\n", l, r, p);
    }
    fclose(f);
    
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10);
    gen_one(1000);
    gen_one(10000);
    gen_one(30000);
    gen_one(100000);

    gen_good(100000);   //卡快速幂
    gen_bad(100000);    //卡莫队指针


    return 0;
}