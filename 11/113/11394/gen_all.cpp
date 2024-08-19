#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11394);
int pid;
char fn[1000];

void gen_one() {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int T = 1e5;
    int N = 1e9;
    vector<pair<int,int>> d;
    set<pair<int,int>> ds;
    auto push = [&] (int n, int k) {
        auto t = make_pair(n, k);
        if (ds.count(t)) return;
        if (n > N || k > N) return;
        d.push_back(t);
        ds.insert(t);
    };
    for (int n = 1; n <= 30; n ++) {
        for (int k = 0; k <= n; k ++) {
            push(n, k);
        }
    }
    for (int i = 2; i <= 9; i ++) {
        int m = pow(10, i);
        for (int n = m; n >= m - 10; n --) {
            for (int k = 0; k <= 10; k ++) {
                push(n, k);
                push(n, n - k);
            }
            for (int j = 1; j <= 10; j ++) {
                int k = Rand() % (n + 1);
                push(n, k);
            }
        }
    }
    for (int i = 1; i <= 100; i ++) {
        int n = Rand() % N + 1;
        int k = Rand() % N + 1;
        if (n < k) swap(n, k);
        push(n, k);
    }
    for (; d.size() < T; ) {
        int n = Rand() % N + 1, k = 1;
        if (Rand() % 3) {
            for (; Rand() % 7 && k < n; k = k << 1 | Rand() % 2);
        } else {
            k = Rand() % (n + 1);
        }
        push(n, k);
    }

    fprintf(f, "%d\n", T);
    for (int i = 0; i < T; i ++) {
        int n = d[i].first, k = d[i].second;
        fprintf(f, "%d %d\n", n, k);
    }
    fclose(f);
    // sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    // system(fn);
}

int main() {
    gen_one();
}