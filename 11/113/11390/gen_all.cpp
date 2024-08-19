#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11390);
int pid;
char fn[1000];

const int MAX_N = 400000 + 5;

pair<int,int> e[MAX_N];
int q[MAX_N];

void gen_write(int N, int M, int T) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static int p[MAX_N], pi[MAX_N];
    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 1, p + 1 + N, Rand);
    shuffle(e + 1, e + 1 + M, Rand);
    for (int i = 1; i <= N; i ++) pi[p[i]] = i;

    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        int x = e[i].first, y = e[i].second;
        if (Rand() % 2) swap(x, y);
        fprintf(f, "%d %d\n", p[x], p[y]);
    }
    fprintf(f, "%d\n", T);
    for (int i = 1; i <= T; i ++) {
        int x = q[i];
        fprintf(f, "%d\n", p[x]);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

// 没有割点的图
void gen_one_0(int N, int M) {
    set<pair<int,int>> es;
    for (int i = 1; i <= M; i ++) {
        int x, y;
        if (i < N) {
            x = i, y = i + 1;
        } else {
            if (N == M) {
                x = 1, y = N;
            } else {
                do {
                    x = Rand() % N + 1;
                    y = Rand() % N + 1;
                    if (x > y) swap(x, y);
                    if (i == N) x = 1;
                    if (i == N + 1) y = N;
                } while (x == y || es.count(make_pair(x, y)));
            }
        }
        e[i] = make_pair(x, y);
        es.insert(make_pair(x, y));
    }

    int T = 1e5 / N;
    set<int> ts;
    for (int i = 1; i <= T; i ++) {
        int x;
        do {
            x = Rand() % N + 1;
        } while (ts.count(x));
        ts.insert(x);
        q[i] = x;
    }
    gen_write(N, M, T);
}

// 单个割点
void gen_one_1(int N, int M) {
    int M1 = 0;
    int C = Rand() % min((int)sqrt(N), M - N + 1) + 1;

    set<pair<int,int>> es;
    static vector<int> ver[MAX_N];
    static int cnt[MAX_N];
    for (int j = 1; j <= C; j ++) {
        ver[j].clear();
        ver[j].push_back(1);
        cnt[j] = 0;
    }
    for (int i = 2; i <= N; i ++) {
        if (i <= C * 2 + 1 || Rand() % 100) {
            int j = Rand() % C + 1;
            if (Rand() % 3 == 0) j = Rand() % min(C, 10) + 1;
            if (i <= C * 2 + 1) j = i >> 1;
            e[++ M1] = make_pair(ver[j].back(), i);
            es.insert(e[M1]);
            ver[j].push_back(i);
        } else {
            e[++ M1] = make_pair(1, i);
            es.insert(e[M1]);
        }
    }
    long long M2 = 0;
    for (int j = 1; j <= C; j ++) {
        assert(ver[j].size() >= 3);
        e[++ M1] = make_pair(1, ver[j].back());
        es.insert(e[M1]);
        cnt[j] = ver[j].size();
        M2 += (cnt[j] - 1) * (cnt[j] - 2ll) / 2;
    }
    if (M > M1 + M2) M = M1 + M2;

    for (int j, n, x, y; M1 < M; ) {
        do {
            j = Rand() % C + 1;
            n = ver[j].size();
        } while (cnt[j] == n * (n - 1ll) / 2);
        cnt[j] ++;
        do {
            x = ver[j][Rand() % n];
            y = ver[j][Rand() % n];
            if (x > y) swap(x, y);
        } while (x == y || es.count(make_pair(x, y)));
        e[++ M1] = make_pair(x, y);
        es.insert(e[M1]);
    }

    int T = 1e5 / N;
    set<int> ts;
    for (int i = 1; i <= T; i ++) {
        int x;
        do {
            x = Rand() % N + 1;
            if (i == 1) x = 1;
        } while (ts.count(x));
        ts.insert(x);
        q[i] = x;
    }
    gen_write(N, M, T);
}

// 多个割点
void gen_one_2(int N, int M) {
    int M1 = 0;
    int C = Rand() % min((int)sqrt(N), M - N + 1) + 1;

    set<pair<int,int>> es;
    static vector<int> ver[MAX_N];
    static int cnt[MAX_N];
    for (int j = 1; j <= C; j ++) {
        ver[j].clear();
        cnt[j] = 0;
    }
    for (int i = 2; i <= N; i ++) {
        if (i <= C * 2 + 1 || Rand() % 100) {
            int j = Rand() % C + 1;
            if (Rand() % 3 == 0) j = Rand() % min(C, 10) + 1;
            if (i <= C * 2 + 1) j = i >> 1;
            ver[j].push_back(i);
        } else {
            e[++ M1] = make_pair(1, i);
            es.insert(e[M1]);
        }
    }

    ver[0].clear();
    ver[0].push_back(1);
    long long M2 = 0;
    for (int j = 1; j <= C; j ++) {
        int n = ver[0].size();
        int x = ver[0][Rand() % n];
        for (int y: ver[j]) ver[0].push_back(y);
        ver[j].push_back(x);

        assert(ver[j].size() >= 3);
        sort(ver[j].begin(),ver[j].end());
        n = ver[j].size();
        for (int i = 1; i < n; i ++) {
            e[++ M1] = make_pair(ver[j][i - 1], ver[j][i]);
            es.insert(e[M1]);
        }
        e[++ M1] = make_pair(ver[j][0], ver[j].back());
        es.insert(e[M1]);
        cnt[j] = ver[j].size();
        M2 += (cnt[j] - 1) * (cnt[j] - 2ll) / 2;
    }
    if (M > M1 + M2) M = M1 + M2;

    for (int j, n, x, y; M1 < M; ) {
        do {
            j = Rand() % C + 1;
            n = ver[j].size();
        } while (cnt[j] == n * (n - 1ll) / 2);
        cnt[j] ++;
        do {
            x = ver[j][Rand() % n];
            y = ver[j][Rand() % n];
            if (x > y) swap(x, y);
        } while (x == y || es.count(make_pair(x, y)));
        e[++ M1] = make_pair(x, y);
        es.insert(e[M1]);
    }

    int T = 1e5 / N;
    set<int> ts;
    for (int i = 1; i <= T; i ++) {
        int x;
        do {
            x = Rand() % N + 1;
            if (i == 1) x = 1;
        } while (ts.count(x));
        ts.insert(x);
        q[i] = x;
    }
    gen_write(N, M, T);
}

// 一个大度割点，反复问它，卡基于度数的假算法
void gen_one_3(int N, int M) {
    set<pair<int,int>> es;
    M = 0;
    for (int i = 2, c; i <= N; i += c) {
        for (c = 1; Rand() % 2; c ++);
        c = min(c, N - i + 1);
        e[++ M] = make_pair(1, i);
        es.insert(e[M]);
        if (c > 1) {
            for (int j = 1; j < c; j ++) {
                e[++ M] = make_pair(i + j - 1, i + j);
                es.insert(e[M]);
            }
            e[++ M] = make_pair(1, i + c - 1);
            es.insert(e[M]);
        }
    }

    int T = 1e5 / N;
    set<int> ts;
    for (int i = 1, x; i <= T; i ++) {
        do {
            x = Rand() % N + 1;
        } while (ts.count(x));
        if (Rand() % 100) x = 1;
        q[i] = x;
    }
    gen_write(N, M, T);
}

int main() {
    gen_one_0(5e3, 2e5);
    gen_one_0(1e5, 1e5);
    gen_one_0(1e5, 2e5);

    gen_one_1(5e3, 2e5);
    gen_one_1(1e5, 1e5);
    gen_one_1(1e5, 2e5);
    
    gen_one_2(1e5, 2e5);

    // N小M大T大，坑人的情况
    gen_one_0(316, 5e3);
    gen_one_0(633, 2e5);

    // 度数特别大
    gen_one_3(1e5, 2e5);
    return 0;
}