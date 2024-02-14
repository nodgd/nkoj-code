#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(998);
int sid, pid;
char fn[1000];

const int MAX_N = 100000 + 5;
const int MAX_M = 300000 + 5;

int N, M;
vector<pair<int,int>> edge;
set<pair<int,int>> es;

void add_edge(int x, int y) {
    if (!es.count(make_pair(x, y))) {
        es.insert(make_pair(x, y));
        es.insert(make_pair(y, x));
        edge.push_back(make_pair(x, y));
    }
}
void gen_write() {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    assert(2 <= N && N <= 100000);
    assert(N - 1 <= M && M <= 300000);
    if (sid == 1) assert(N <= 10);
    if (sid == 2) assert(N <= 20);
    if (sid == 3) assert(M == N - 1);
    if (sid == 4) assert(M == N * (N - 1ll) / 2);
    if (sid == 5) assert(N <= 100 && M <= 300);
    if (sid == 6) assert(N <= 1000 && M <= 3000);
    fprintf(f, "%d %d\n", N, M);
    assert((int)edge.size() == M);
    shuffle(edge.begin(), edge.end(), Rand);
    es.clear();
    for (int i = 0; i < M; i ++) {
        int x = edge[i].first, y = edge[i].second;
        assert(1 <= x && x <= N);
        assert(1 <= y && y <= N);
        assert(x != y);
        assert(!es.count(make_pair(x, y)));
        es.insert(make_pair(x, y));
        es.insert(make_pair(y, x));
        if (Rand() & 1) swap(x, y);
        fprintf(f, "%d %d\n", x, y);
    }
    fclose(f);
    fprintf(stderr, "%s: ", fn);
    sprintf(fn, "my-1.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
    edge.clear();
    es.clear();
}

void gen_one(int N_, int M_, int K, string Ty = "") {
    N = N_, M = M_;
    K = min(K, N - 1);
    static int p[MAX_N], vfa[MAX_N];
    static long long eex[MAX_N];
    static vector<int> ver[MAX_N];
    for (int i = 0; i <= K; i ++) ver[i].clear();
    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 2, p + N, Rand);
    ver[0].push_back(1);
    for (int i = 2; i <= N; i ++) {
        int k = Rand() % K + 1;
        if (i == N) k = K;
        if (i <= K + 1) k = i - 1;
        ver[k].push_back(p[i]);
    }
    long long Ml = 0, Mr = 0;
    for (int k = 1; k <= K; k ++) {
        int n = ver[k].size() + 1;
        Ml += n == 2 ? 1 : n;
        Mr += n * (n - 1ll) >> 1;
        eex[k] = (n * (n - 1ll) >> 1) - (n == 2 ? 1 : n);
    }
    if (M < Ml) M = Ml;
    if (M > Mr) M = Mr;
    assert(N - 1 <= M && M <= 3e5);
    for (int k = 1; k <= K; k ++) {
        vfa[k] = ver[k - 1].back();
    }
    if (Ty == "bad") {
        assert(K > 1);
        int k = Rand() % (K - 1) + 2;
        int kk = Rand() % (k - 1);
        int n = ver[kk].size();
        vfa[k] = ver[kk][Rand() % n];
    }
    for (int k = 1; k <= K; k ++) {
        vector<int> v = ver[k];
        v.push_back(vfa[k]);
        shuffle(v.begin(), v.end(), Rand);
        int n = v.size();
        for (int i = 1; i < n; i ++) {
            add_edge(v[i - 1], v[i]);
        }
        if (n > 2) {
            add_edge(v[0], v[n - 1]);
        }
    }
    int M1 = M - edge.size();
    assert(M1 >= 0);
    for (; M1 --; ) {
        int k, x, y, n;
        do {
            k = Rand() % K + 1;
        } while (eex[k] == 0);
        n = ver[k].size();
        do {
            x = Rand() % (n + 1);
            x = x < n ? ver[k][x] : vfa[k];
            y = Rand() % (n + 1);
            y = y < n ? ver[k][y] : vfa[k];
        } while (x == y || es.count(make_pair(x, y)));
        add_edge(x, y);
        eex[k] --;
    }
    gen_write();
}
void gen_tree(int N_, string Ty = "") {
    N = N_, M = N - 1;
    if (N == 3) {
        if (Ty == "") {
            add_edge(1, 2);
            add_edge(2, 3);
        } else if (pid & 1) {
            add_edge(1, 2);
            add_edge(1, 3);
        } else {
            add_edge(1, 3);
            add_edge(2, 3);
        }
        gen_write();
        return;
    }

    static int p[MAX_N];
    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 2, p + N, Rand);

    if (Ty == "") {
        for (int i = 1; i < N; i ++) {
            add_edge(p[i], p[i + 1]);
        }
    } else if (pid & 1) {
        static int fa[MAX_N];
        for (int ok = 0; ok == 0; ) {
            for (int i = 2; i <= N; i ++) {
                fa[i] = i - 1;
                if (Rand() % 100 == 0 && i > 2) {
                    fa[i] = Rand() % (i - 2) + 1;
                    ok = 1;
                }
            }
        }
        for (int i = 2; i <= N; i ++) {
            add_edge(p[i], p[fa[i]]);
        }
    } else {
        int k = Rand() % (N - 2) + 2;
        reverse(p + k, p + N + 1);
        reverse(p + k, p + N);
        assert(p[N - 1] == N);
        for (int i = 2; i < N; i ++) {
            add_edge(p[i - 1], p[i]);
        }
        int t = Rand() % (N - 1) + 1;
        add_edge(p[t], p[N]);
    }
    gen_write();
}
void gen_full(int N_) {
    N = N_;
    assert(N <= 1000);
    M = N * (N - 1ll) >> 1;
    assert(M <= 300000);

    for (int i = 1; i <= N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            add_edge(i, j);
        }
    }
    gen_write();
}

int main() {
    sid = 0, pid = 0;
    gen_one(20, 50, 3);
    gen_one(100, 300, 1);
    gen_one(1000, 3000, 10, "bad");
    gen_one(100000, 300000, 30);

    sid = 1, pid = 0;
    gen_tree(2);
    gen_tree(3);
    gen_tree(3, "bad");
    gen_tree(3, "bad");
    gen_full(3);
    gen_tree(4);
    gen_tree(4, "bad");
    gen_tree(4, "bad");
    gen_full(4);
    gen_one(10, 10, 1);
    gen_one(10, 30, 1);
    gen_one(10, 25, 2);
    gen_one(10, 18, 2, "bad");
    gen_one(10, 12, 3);
    gen_one(10, 12, 3, "bad");
    gen_one(10, 18, 3);
    gen_one(10, 14, 5);
    gen_one(10, 14, 5, "bad");
    gen_one(10, 14, 8);
    gen_one(10, 14, 8, "bad");
    gen_tree(10);
    gen_tree(10, "bad");
    gen_tree(10, "bad");
    gen_full(10);

    sid = 2, pid = 0;
    gen_one(20, 20, 1);
    gen_one(20, 133, 1);
    gen_one(20, 80, 2);
    gen_one(20, 80, 2, "bad");
    gen_one(20, 80, 3);
    gen_one(20, 50, 4);
    gen_one(20, 50, 4, "bad");
    gen_one(20, 30, 7);
    gen_one(20, 30, 7, "bad");
    gen_one(20, 30, 14);
    gen_one(20, 30, 14, "bad");
    gen_tree(20);
    gen_tree(20, "bad");
    gen_tree(20, "bad");
    gen_full(20);

    sid = 3, pid = 0;
    gen_tree(2);
    gen_tree(3);
    gen_tree(3, "bad");
    gen_tree(3, "bad");
    gen_tree(4);
    gen_tree(4, "bad");
    gen_tree(4, "bad");
    gen_tree(10);
    gen_tree(10, "bad");
    gen_tree(10, "bad");
    gen_tree(100);
    gen_tree(100, "bad");
    gen_tree(100, "bad");
    gen_tree(1000);
    gen_tree(1000, "bad");
    gen_tree(1000, "bad");
    gen_tree(100000);
    gen_tree(100000, "bad");
    gen_tree(100000, "bad");

    sid = 4, pid = 0;
    gen_full(2);
    gen_full(3);
    gen_full(4);
    gen_full(5);
    gen_full(10);
    gen_full(100);
    gen_full(300);
    gen_full(447);

    sid = 5, pid = 0;
    gen_tree(100);
    gen_tree(100, "bad");
    gen_tree(100, "bad");
    gen_full(24);
    gen_one(100, 300, 1);
    gen_one(100, 300, 2);
    gen_one(100, 300, 2, "bad");
    gen_one(100, 300, 3);
    gen_one(100, 300, 3, "bad");
    gen_one(100, 300, 10);
    gen_one(100, 300, 30);
    gen_one(100, 300, 30, "bad");
    gen_one(100, 150, 50);
    gen_one(100, 150, 50, "bad");
    gen_one(100, 150, 80);
    gen_one(100, 150, 80, "bad");

    sid = 6, pid = 0;
    gen_tree(1000);
    gen_tree(1000, "bad");
    gen_tree(1000, "bad");
    gen_full(77);
    gen_one(1000, 3000, 1);
    gen_one(1000, 3000, 2);
    gen_one(1000, 3000, 2, "bad");
    gen_one(1000, 3000, 3);
    gen_one(1000, 3000, 3, "bad");
    gen_one(1000, 3000, 10);
    gen_one(1000, 3000, 30);
    gen_one(1000, 3000, 30, "bad");
    gen_one(1000, 3000, 100);
    gen_one(1000, 3000, 100, "bad");
    gen_one(1000, 1500, 500);
    gen_one(1000, 1500, 500, "bad");
    gen_one(1000, 1500, 800);
    gen_one(1000, 1500, 800, "bad");

    sid = 7, pid = 0;
    gen_tree(100000);
    gen_tree(100000, "bad");
    gen_tree(100000, "bad");
    gen_full(447);
    gen_one(100000, 300000, 1);
    gen_one(100000, 300000, 2);
    gen_one(100000, 300000, 2, "bad");
    gen_one(100000, 300000, 3);
    gen_one(100000, 300000, 3, "bad");
    gen_one(100000, 300000, 10);
    gen_one(100000, 300000, 30);
    gen_one(100000, 300000, 30, "bad");
    gen_one(100000, 300000, 100);
    gen_one(100000, 300000, 100, "bad");
    gen_one(100000, 150000, 500);
    gen_one(100000, 150000, 500, "bad");
    gen_one(100000, 150000, 5000);
    gen_one(100000, 150000, 5000, "bad");
    gen_one(100000, 150000, 50000);
    gen_one(100000, 150000, 50000, "bad");
    gen_one(100000, 150000, 80000);
    gen_one(100000, 150000, 80000, "bad");

    return 0;
}