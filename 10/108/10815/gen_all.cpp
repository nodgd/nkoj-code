#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x1081a);
int sid, pid;
char fn[10000];

const int MAX_N = 100000 + 5;

int N, M;
pair<int,int> e[MAX_N];
int vt[MAX_N], p[MAX_N];

void gen_one_graph(int n, int m, int n1) {
    assert(n1 <= n);
    long long ml = n1 * (n1 - 1ll) / 2;
    long long mr = ml + 1ll * n1 * (n - n1);
    mr = min(mr, 100000ll);
    set<pair<int,int>> es;
    assert(ml <= mr);
    if (m == -1) {
        m = Rand() % (mr - ml + 1) + ml;
    } else {
        assert(ml <= m && m <= mr);
    }

    for (int i = 1; i <= n; i ++) {
        vt[i] = 0;
    }
    for (int i = 1, j; i <= n1; i ++) {
        do {
            j = Rand() % n + 1;
        } while (vt[j]);
        vt[j] = 1;
    }
    vector<int> v0, v1;
    for (int i = 1; i <= n; i ++) {
        (vt[i] ? v1 : v0).push_back(i);
    }

    int m_ = 0;
    for (int i = 0; i < n1; i ++) {
        for (int j = i + 1; j < n1; j ++) {
            e[++ m_] = make_pair(v1[i], v1[j]);
            es.insert(make_pair(v1[i], v1[j]));
            es.insert(make_pair(v1[j], v1[i]));
        }
    }
    shuffle(v0.begin(), v0.end(), Rand);
    while (m - m_ >= n1 && Rand() % 2) {
        int x = v0.back();
        v0.pop_back();
        for (int y: v1) {
            assert(!es.count(make_pair(x, y)));
            e[++ m_] = make_pair(x, y);
            es.insert(make_pair(x, y));
            es.insert(make_pair(y, x));
        }
    }
    for (; m_ < m; ) {
        int x, y;
        do {
            x = v1[Rand() % n1];
            y = v0[Rand() % (n - n1)];
        } while (es.count(make_pair(x, y)));
        e[++ m_] = make_pair(x, y);
        es.insert(make_pair(x, y));
        es.insert(make_pair(y, x));
    }
    M = m;
}
void gen_anti_graph() {
    assert(N * (N - 1ll) / 2 - M <= 1e5);
    static bitset<1024> b[1024];
    for (int i = 1; i <= N; i ++) b[i].reset();
    for (int i = 1; i <= M; i ++) {
        int x = e[i].first, y = e[i].second;
        if (x > y) swap(x, y);
        b[x].set(y);
    }
    M = 0;
    for (int i = 1; i <= N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            if (!b[i][j]) {
                e[++ M] = make_pair(i, j);
            }
        }
    }
}
void gen_one_write(FILE *&f) {
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 1, p + 1 + N, Rand);
    shuffle(e + 1, e + 1 + M, Rand);
    set<pair<int,int>> es;
    for (int i = 1; i <= M; i ++) {
        int x = e[i].first, y = e[i].second;
        if (x > y) swap(x, y);
        assert(!es.count(make_pair(x, y)));
        es.insert(make_pair(x, y));
        if (Rand() & 1) swap(x, y);
        fprintf(f, "%d %d\n", x, y);
    }
}

void gen_sub1_small() {
    int T = 0;
    stringstream SS;
    auto write = [&] () {
        if (T == 0) return;
        sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d\n", T);
        while (!SS.eof()) {
            string s;
            getline(SS, s);
            fprintf(f, "%s\n", s.c_str());
        }
        fclose(f);
        sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
        system(fn);
        T = 0;
        SS.clear();
    };
    auto push = [&] () {
        if (T == 20) write();
        T ++;
        SS << N << " " << M << "\n";
        for (int i = 1; i <= N; i ++) p[i] = i;
        shuffle(p + 1, p + 1 + N, Rand);
        set<pair<int,int>> es;
        shuffle(e + 1, e + 1 + M, Rand);
        for (int i = 1; i <= M; i ++) {
            int x = e[i].first, y = e[i].second;
            assert(!es.count(make_pair(x, y)));
            es.insert(make_pair(x, y));
            if (Rand() & 1) swap(x, y);
            SS << p[x] << " " << p[y] << "\n";
        }
        // SS << "\n";
    };

    N = 1, M = 0;
    push();

    N = 2;
    M = 0;
    push();
    M = 1, e[1] = make_pair(1, 2);
    push();

    N = 3;
    M = 0;
    push();
    M = 1, e[1] = make_pair(1, 2);
    push();push();
    M = 2, e[2] = make_pair(1, 3);
    push();push();
    M = 3, e[3] = make_pair(2, 3);
    push();

    for (N = 4; N <= 7; N ++) {
        for (int n = 1; n <= N; n ++) {
            gen_one_graph(N, -1, n);
            push();
            gen_one_graph(N, -1, n);
            push();
        }
    }
    for (N = 10; N <= 20; N += 5) {
        set<int> sn;
        for (int tid = 1; tid <= 3; tid ++) {
            int n;
            do {
                n = Rand() % (N + 1);
            } while (sn.count(n));
            sn.insert(n);
            gen_one_graph(N, -1, n);
            push();
            gen_anti_graph();
            push();
        }
    }
    write();
}

void gen_sub1_one() {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    int T = 20;
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        N = 20;
        int n = tid;
        gen_one_graph(N, -1, n);
        printf("sub1: gen_one_graph: N=%d, M=%d, n=%d\n", N, M, n);
        gen_one_write(f);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

void gen_sub2_one(int N_) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    int T = 20;
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        N = N_;
        if (N_ == -1) {
            N = Rand() % 5;
            N = 20 * pow(10, N);
            N = min(N, 100000);
        }
        for (; N > N_ / 2 && Rand() % 3; N --);
        M = 20;
        for (; M > 0 && Rand() % 3 == 0; M --);

        int n = 0;
        do {
            n = 0;
            for (; n * (n + 1ll) / 2 <= M; n ++);
            for (; n > 1 && Rand() % 3 == 0; n --);
        } while (n * (n - 1ll) / 2 + 1ll * n * (N - n) < M);
        printf("sub2: gen_one_graph: N=%d, M=%d, n=%d\n", N, M, n);
        gen_one_graph(N, M, n);
        gen_one_write(f);
    }

    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

void gen_sub3_one(int N_) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    int T = 20;
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        N = N_;
        if (N_ == -1) {
            N = Rand() % 1000 + 1;
            N = min(N, 447);
        }
        for (; N > N_ / 2 && Rand() % 3; N --);
        M = 20;
        for (; M > 0 && Rand() % 3 == 0; M --);

        int n = 0;
        do {
            n = 0;
            for (; n * (n + 1ll) / 2 <= M; n ++);
            for (; n > 1 && Rand() % 3 == 0; n --);
        } while (n * (n - 1ll) / 2 + 1ll * n * (N - n) < M);
        printf("sub3: gen_one_graph: N=%d, M=%d, n=%d\n", N, M, n);
        gen_one_graph(N, M, n);
        gen_anti_graph();
        assert(M >= N * (N - 1ll) / 2 - 20);
        gen_one_write(f);
    }

    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

void gen_sub4_one(int N_) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    int T = 20;
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        N = N_;
        if (N_ == -1) {
            N = Rand() % 150000 + 1;
            N = min(N, 100000);
        }
        for (; N > N_ / 2 && Rand() % 3; N --);

        M = min(100000ll, N * (N - 1ll) / 2);
        for (; M > 0 && Rand() % 3 == 0; M --);

        int n = 0;
        do {
            n = 0;
            for (; n * (n + 1ll) / 2 <= M; n ++);
            if (Rand() % 2) {
                for (; n > 1 && Rand() % 5; n --);
            } else {
                n = Rand() % n + 1;
            }
        } while (n * (n - 1ll) / 2 + 1ll * n * (N - n) < M);
        printf("sub4: gen_one_graph: N=%d, M=%d, n=%d\n", N, M, n);
        gen_one_graph(N, M, n);
        gen_one_write(f);
    }

    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

void gen_sample_2() {
    sprintf(fn, "data/juan2.in");
    FILE *f = fopen(fn, "w");

    int T = 8;
    fprintf(f, "%d\n", T);
    int N_ = -1;

    for (int tid = 1; tid <= 2; tid ++) {
        N = 20;
        int n = tid;
        gen_one_graph(N, -1, n);
        printf("sample: gen_one_graph: N=%d, M=%d, n=%d\n", N, M, n);
        gen_one_write(f);
    }
    for (int tid = 1; tid <= 2; tid ++) {
        N = N_;
        if (N_ == -1) {
            N = Rand() % 5;
            N = 20 * pow(10, N);
            N = min(N, 100000);
        }
        for (; N > N_ / 2 && Rand() % 3; N --);
        M = 20;
        for (; M > 0 && Rand() % 3 == 0; M --);

        int n = 0;
        do {
            n = 0;
            for (; n * (n + 1ll) / 2 <= M; n ++);
            for (; n > 1 && Rand() % 3 == 0; n --);
        } while (n * (n - 1ll) / 2 + 1ll * n * (N - n) < M);
        printf("sample: gen_one_graph: N=%d, M=%d, n=%d\n", N, M, n);
        gen_one_graph(N, M, n);
        gen_one_write(f);
    }
    for (int tid = 1; tid <= 2; tid ++) {
        N = N_;
        if (N_ == -1) {
            N = Rand() % 1000 + 1;
            N = min(N, 447);
        }
        for (; N > N_ / 2 && Rand() % 3; N --);
        M = 20;
        for (; M > 0 && Rand() % 3 == 0; M --);

        int n = 0;
        do {
            n = 0;
            for (; n * (n + 1ll) / 2 <= M; n ++);
            for (; n > 1 && Rand() % 3 == 0; n --);
        } while (n * (n - 1ll) / 2 + 1ll * n * (N - n) < M);
        printf("sample: gen_one_graph: N=%d, M=%d, n=%d\n", N, M, n);
        gen_one_graph(N, M, n);
        gen_anti_graph();
        assert(M >= N * (N - 1ll) / 2 - 20);
        gen_one_write(f);
    }
    for (int tid = 1; tid <= 2; tid ++) {
        N = N_;
        if (N_ == -1) {
            N = Rand() % 150000 + 1;
            N = min(N, 100000);
        }
        for (; N > N_ / 2 && Rand() % 3; N --);

        M = min(100000ll, N * (N - 1ll) / 2);
        for (; M > 0 && Rand() % 3 == 0; M --);

        int n = 0;
        do {
            n = 0;
            for (; n * (n + 1ll) / 2 <= M; n ++);
            if (Rand() % 2) {
                for (; n > 1 && Rand() % 5; n --);
            } else {
                n = Rand() % n + 1;
            }
        } while (n * (n - 1ll) / 2 + 1ll * n * (N - n) < M);
        printf("sample: gen_one_graph: N=%d, M=%d, n=%d\n", N, M, n);
        gen_one_graph(N, M, n);
        gen_one_write(f);
    }

    fclose(f);
    sprintf(fn, "std.exe < data/juan2.in > data/juan2.ans");
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_sub1_small();
    gen_sub1_one();
    gen_sub1_one();

    sid = 2, pid = 0;
    gen_sub2_one(20);
    gen_sub2_one(200);
    gen_sub2_one(2000);
    gen_sub2_one(20000);
    gen_sub2_one(100000);
    gen_sub2_one(-1);
    gen_sub2_one(-1);

    sid = 3, pid = 0;
    gen_sub3_one(20);
    gen_sub3_one(100);
    gen_sub3_one(300);
    gen_sub3_one(447);
    gen_sub3_one(-1);
    gen_sub3_one(-1);

    sid = 4, pid = 0;
    gen_sub4_one(100000);
    gen_sub4_one(100000);
    gen_sub4_one(-1);
    gen_sub4_one(-1);

    gen_sample_2();
    return 0;
}