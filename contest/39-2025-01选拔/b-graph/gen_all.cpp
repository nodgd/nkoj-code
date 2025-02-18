#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(2025001);
int pid;
char fn[1000];

const int MAX_N = 200000 + 5;
const int MAX_M = 500000 + 5;

void gen_one(int n_, int N_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int N = N_, n = n_;
    if (pid == 5 || pid == 7 || pid == 19) {
        do {
            N -= Rand() % (N / 10);
            n -= Rand() % (n / 10);
        } while (N < n);
    }
    int A, B;
    do {
        A = Rand() % (n + 1);
        B = A + Rand() % 3 * 2 - 2;
        if (pid == 5) A = 2, B = 4;
        if (pid == 6) A = 6, B = 0;
    } while (A % 2 || B < 0);
    
    int M = 5e5, m = 5e5;
    if (pid <= 4) M = m = 100;

    auto gen_edge = [] (int n, int m, int k, vector<pair<int,int>> &e) {
        static int a[MAX_N];
        for (int i = 1; i <= n; i ++) a[i] = 0;
        for (int i = 1, j; i <= k; i ++) {
            do {
                j = Rand() % n + 1;
            } while (a[j]);
            a[j] = 1;
        }
        for (int i = m - n; i >= 1; i --) {
            int x, y;
            while (1) {
                x = Rand() % n + 1;
                if (k - a[x] + !a[x] > i * 2 - 1) continue;
                break;
            }
            k = k - a[x] + !a[x];
            a[x] ^= 1;
            while (1) {
                y = Rand() % n + 1;
                if (x == y) continue;
                if (k - a[y] + !a[y] > i * 2 - 2) continue;
                if (k - a[y] + !a[y] == 0 && i == 2) continue;
                break;
            }
            k = k - a[y] + !a[y];
            a[y] ^= 1;
            e.push_back(make_pair(x, y));
        }
        for (int i = 1; i <= n; i ++) a[i] = i;
        shuffle(a + 1, a + 1 + n, Rand);
        for (int i = 1; i <= n; i ++) {
            int x = a[i], y = i > 1 ? a[i - 1] : a[n];
            if (Rand() % 2) swap(x, y);
            e.push_back(make_pair(x, y));
        }
        assert(e.size() == m);
        shuffle(e.begin(), e.end(), Rand);
    };
    vector<pair<int,int>> E, e;
    gen_edge(N, M, A, E);
    gen_edge(n, m, B, e);

    fprintf(f, "%d %d\n", N, M);
    for (int i = 0; i < M; i ++) {
        fprintf(f, "%d %d\n", E[i].first, E[i].second);
    }
    fprintf(f, "%d %d\n", n, m);
    for (int i = 0; i < m; i ++) {
        fprintf(f, "%d %d\n", e[i].first, e[i].second);
    }
    fclose(f);
    sprintf(fn, "my-1.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(6, 10);
    gen_one(6, 10);
    gen_one(15, 15);
    gen_one(15, 15);
    gen_one(1e3, 1e3);

    gen_one(1e3, 1e3);
    gen_one(1e3, 1e3);
    gen_one(1e3, 1e3);
    gen_one(2e5, 2e5);
    gen_one(2e5, 2e5);
    return 0;
}