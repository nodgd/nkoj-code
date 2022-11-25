#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x99b);
int sid, pid;
char fn[1000];

const int MAX_N = 200000 + 5;

int N, M;
int a[MAX_N], al[MAX_N], alast[MAX_N];
pair<int,int> b[MAX_N];

void gen_write() {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d\n", N, M);
    shuffle(b + 1, b + 1 + M + M, Rand);
    set<pair<int,int>> s;
    for (int i = 1; i <= M << 1; i ++) {
        fprintf(f, "%d %d\n", b[i].first, b[i].second);
        assert(1 <= b[i].first);
        assert(b[i].first <= b[i].second);
        assert(b[i].second <= N);
        assert(!s.count(b[i]));
        s.insert(b[i]);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
    sprintf(fn, "data/%d-%02d.out", sid, pid);
    f = fopen(fn, "r");
    int ans = 0;
    fscanf(f, "%d", &ans);
    fclose(f);
    fprintf(stderr, "sid=%d, pid=%d, ans=%s\n", sid, pid, ans == -1 ? "No" : "Yes");
}

void gen_full(int N_) {
    fprintf(stderr, "gen_full: N=%d\n", N_);
    N = N_, M = N_;
    set<pair<int,int>> s;
    for (int i = 1; i <= M; i ++) {
        b[i] = make_pair(i, i);
        int l, r;
        do {
            l = Rand() % N + 1;
            r = Rand() % N + 1;
            if (l > r) swap(l, r);
            b[i + M] = make_pair(l, r);
        } while (l == r || s.count(b[i + M]));
        s.insert(b[i + M]);
    }
    gen_write();
}
void gen_n_eq_2() {
    fprintf(stderr, "gen_n_eq_2:\n");
    // [1, 1]
    N = 2, M = 1;
    b[1] = make_pair(1, 1);
    b[2] = make_pair(1, 2);
    gen_write();

    // [1, 1]
    N = 2, M = 1;
    b[1] = make_pair(2, 2);
    b[2] = make_pair(1, 2);
    gen_write();

    // No
    N = 2, M = 1;
    b[1] = make_pair(1, 1);
    b[2] = make_pair(2, 2);
    gen_write();
}
void gen_n_small(int N_) {
    fprintf(stderr, "gen_n_small: N=%d\n", N_);
    N =  N_;
    int K = 0;
    for (int l = 1; l <= N; l ++) {
        for (int r = l; r <= N; r ++) {
            b[++ K] = make_pair(l, r);
        }
    }

    // M = 1
    M = 1;
    for (int i = 1; i <= 3; i ++) {
        shuffle(b + 1, b + 1 + K, Rand);
        gen_write();
    }

    // M = 2
    M = 2;
    if (K < M << 1) return;
    for (int i = 1; i <= 2; i ++) {
        shuffle(b + 1, b + 1 + K, Rand);
        gen_write();
    }

    // M = N
    gen_full(N_);
}

void gen_rand(int N_, int M_) {
    fprintf(stderr, "gen_rand: N=%d, M=%d\n", N_, M_);
    // maybe No
    N = N_, M = M_;
    assert(N * (N + 1ll) / 2 >= M << 1);
    set<pair<int,int>> s;
    for (int i = 1; i <= M << 1; i ++) {
        int l, r;
        do {
            l = Rand() % N + 1;
            r = Rand() % N + 1;
            if (l > r) swap(l, r);
            b[i] = make_pair(l, r);
        } while (s.count(b[i]));
        s.insert(b[i]);
    }
    gen_write();
}

void gen_construct(int N_, int M_, int A) {
    fprintf(stderr, "gen_construct: N=%d, M=%d, A=%d\n", N_, M_, A);
    // always Yes
    N = N_, M = M_;
    int A_ = A;
    static int ar[MAX_N];
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % A + 1;
        ar[i] = a[i];
    }
    sort(ar + 1, ar + 1 + N);
    A = unique(ar + 1, ar + 1 + N) - ar - 1;
    for (int i = 1; i <= A; i ++) {
        alast[i] = 0;
    }
    long long m = 0, mm = 0;
    for (int i = 1; i <= N; i ++) {
        a[i] = lower_bound(ar + 1, ar + 1 + A, a[i]) - ar;
        al[i] = alast[a[i]], alast[a[i]] = i;
        al[i] = max(al[i - 1], al[i]);
        m += i - al[i], mm += al[i];
    }
    // fprintf(stderr, "m=%lld, mm=%lld\n", m, mm);
    if (m < M || mm < M) {
        return gen_construct(N, M, A_);
    }

    set<pair<int,int>> s;
    for (int i = 1; i <= M; i ++) {
        int l, r;
        do {
            r = Rand() % N + 1;
            l = Rand() % max(1, al[r]) + 1;
            b[i] = make_pair(l, r);
        } while (l > al[r] || s.count(b[i]));
        s.insert(b[i]);
        do {
            r = Rand() % N + 1;
            assert(r > al[r]);
            l = Rand() % (r - al[r]) + al[r] + 1;
            b[i + M] = make_pair(l, r);
        } while (l > r || s.count(b[i + M]));
        s.insert(b[i + M]);
    }
    gen_write();
}
void gen_long(int N_, int M_) {
    fprintf(stderr, "gen_long: N=%d, M=%d\n", N_, M_);
    if (N * (N + 1ll) >> 1 < M << 1) return;
    N = N_, M = M_;
    int i = 1;
    for (int d = N - 1; d >= 0; d --) {
        for (int l = 1; l + d <= N; l ++) {
            b[i ++] = make_pair(l, l + d);
            if (i > M << 1) break;
        }
        if (i > M << 1) break;
    }
    gen_write();
}

int main() {
    sid = 1, pid = 0;
    gen_n_eq_2();
    gen_n_small(3);
    gen_n_small(4);
    gen_n_small(5);
    gen_long(5, 1);
    gen_long(5, 3);
    gen_long(5, 5);

    sid = 2, pid = 0;
    gen_full(12);
    gen_rand(7, 12);
    gen_rand(12, 12);
    gen_construct(100, 12, 100);
    gen_construct(5000, 12, 100);
    gen_construct(200000, 12, 5);
    gen_construct(200000, 12, 100);
    gen_construct(200000, 12, 100000);
    gen_construct(200000, 12, 1e9);
    gen_long(20, 12);
    gen_long(200000, 12);

    sid = 3, pid = 0;
    gen_full(20);
    gen_rand(20, 20);
    gen_rand(20, 50);
    gen_rand(20, 20 * 21 / 2 >> 1);
    gen_rand(20, 12);
    gen_rand(20, 5);
    gen_construct(20, 12, 5);
    gen_construct(20, 12, 20);
    gen_construct(20, 12, 100);
    gen_construct(20, 5, 5);
    gen_construct(20, 5, 20);
    gen_construct(20, 5, 100);
    gen_long(20, 1);
    gen_long(20, 2);
    gen_long(20, 20);
    gen_long(9, 20);

    sid = 4, pid = 0;
    gen_full(5001);
    gen_full(100000);
    gen_rand(632, 100000);
    gen_rand(1000, 100000);
    gen_rand(1000, 1000);
    gen_rand(2000, 1000);
    gen_rand(100000, 100000);
    gen_rand(200000, 100000);
    gen_construct(200000, 100000, 1e9);
    gen_construct(200000, 100000, 1e9);
    gen_construct(200000, 100000, 1e6);
    gen_construct(200000, 100000, 1e6);
    gen_construct(200000, 100000, 1e4);
    gen_construct(200000, 100000, 1e4);
    gen_construct(200000, 100000, 100);
    gen_construct(200000, 100000, 100);
    gen_construct(200000, 100000, 5);
    gen_construct(200000, 100000, 5);
    gen_long(2000, 1000);
    gen_long(200000, 1);
    gen_long(200000, 2);
    gen_long(200000, 1000);
    gen_long(1000, 100000);
    gen_long(200000, 100000);

    return 0;
}