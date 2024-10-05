#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11652);
int pid;
char fn[1000];

const int MAX_N = 200000 + 5;

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static vector<int> a[MAX_N], v;
    static set<int> vs[MAX_N];
    int sm = 200000, X = 1e9;

    vs[0].clear();
    for (int i = 0; i < N; i ++) {
        int x;
        do {
            x = Rand() % (X + 1);
        } while (vs[0].count(x));
        vs[0].insert(x);
    }
    v.clear();
    for (int x: vs[0]) v.push_back(x);
    sort(v.begin(), v.end());

    for (int i = 0; i < N; i ++) {
        a[i].clear();
        a[i].push_back(v[i]);
        sm --;
        vs[i].clear();
        vs[i].insert(v[i]);
    }
    for (int k = 0; k < sm; k ++) {
        int i = k, j;
        while (i >= N - 1 || a[i].size() > N - i) {
            i = Rand() % (N - 1);
        }
        do {
            j = i + 1 + Rand() % 50;
            if (j >= N || Rand() % 5 == 0) {
                j = Rand() % (N - i - 1) + i + 1;
            }
        } while (j <= i || vs[j].count(v[i]));
        a[j].push_back(v[i]);
        vs[j].insert(v[i]);
    }

    shuffle(a, a + N, Rand);

    fprintf(f, "%d\n", N);
    sm = 0;
    for (int i = 0; i < N; i ++) {
        int sz = a[i].size(), mx = a[i][0];
        sm += sz;
        vs[i].clear();
        fprintf(f, "%d", sz);
        shuffle(a[i].begin(), a[i].end(), Rand);
        for (int x: a[i]) {
            assert(0 <= x && x <= 1e9 && x <= mx);
            assert(vs[i].count(x) == 0);
            vs[i].insert(x);
            fprintf(f, " %d", x);
        }
        fprintf(f, "\n");
    }
    assert(sm <= 200000);

    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

void gen_ex1(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static vector<int> a[MAX_N], v;
    static set<int> vs;
    for (int i = 1; i <= N; i ++) a[i].clear();
    int X = 20000;

    for (int i = 1, k; i <= N; i += k) {
        for (k = 2; Rand() % 5; k ++);
        k = min(k, N - i + 1);

        v.clear(), vs.clear();
        for (int j = 0, x; j <= k; j ++) {
            do {
                x = Rand() % (X + 1);
            } while (vs.count(x));
            v.push_back(x);
            vs.insert(x);
        }
        sort(v.begin(), v.end());
        for (int j = 0; j < k; j ++) {
            a[i + j].clear();
            a[i + j].push_back(v[j]);
            a[i + j].push_back(v[j + 1]);
        }
    }

    shuffle(a + 1, a + 1 + N, Rand);
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int sz = a[i].size();
        shuffle(a[i].begin(), a[i].end(), Rand);
        fprintf(f, "%d", sz);
        for (int x: a[i]) {
            fprintf(f, " %d", x);
        }
        fprintf(f, "\n");
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

void gen_ex2(int N, int Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static vector<int> a[MAX_N];
    int X = 1e9;
    int x, y;
    for (int i = 1; i <= N; i ++) {
        if (i == 1 || Rand() % Ty == 0) {
            if (Rand() % 2) {
                do {
                    x = Rand() % (X + 1);
                } while (x == y);
            } else {
                do {
                    y = Rand() % (X + 1);
                } while (x == y);
            }
        }
        a[i].clear();
        a[i].push_back(x);
        a[i].push_back(y);
    }

    shuffle(a + 1, a + 1 + N, Rand);
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int sz = a[i].size();
        shuffle(a[i].begin(), a[i].end(), Rand);
        fprintf(f, "%d", sz);
        for (int x: a[i]) {
            fprintf(f, " %d", x);
        }
        fprintf(f, "\n");
    }

    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(5000);
    gen_one(10000);
    gen_one(20000);
    gen_one(50000);
    gen_one(100000);

    gen_ex1(100000);
    gen_ex2(100000, 200);
    gen_ex2(100000, 1e9);
    return 0;
}