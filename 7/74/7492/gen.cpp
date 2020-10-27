#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, siz[MAX_N];
int fath[MAX_N];
long long f[MAX_N];

void gen_tree(int u, int n) {
    siz[u] = n;
    if (n == 1) {
        fprintf(stderr, "gen_tree(%d,%d)\n", u, n);
        return;
    }
    fprintf(stderr, "gen_tree(%d,%d)\n", u, n);
    vector<int> s;
    if (u == 1) {
        int nn = n - 1;
        for (int i = 1; i <= nn && i <= 5; nn -= i, i ++) {
            s.push_back(i);
        }
        while (nn) {
            int i;
            do {
                i = rand() % (int) s.size();
            } while (i + 1 < (int) s.size() && s[i] + 1 == s[i + 1]);
            s[i] ++, nn --;
        }
    } else {
        int k, x, y, z;
        do {
            k = rand() % 63 + 1;
            k = 4 - (int) pow(k, 0.3333333333333333333333333333333);
        } while (k * (k + 1) / 2 > n - 1);
        // fprintf(stderr, "n=%d k=%d\n", n, k);
        if (k == 1) {
            s.push_back(n - 1);
        } else if (k == 2) {
            do {
                x = rand() % (n - 1) + 1;
                y = n - 1 - x;
            } while (y < 1 || y > n - 1 || x == y);
            s.push_back(x);
            s.push_back(y);
        } else {
            do {
                x = rand() % (n - 1) + 1;
                y = rand() % (n - 1) + 1;
                z = n - 1 - x - y;
            } while (z < 1 || z > n - 1 || x == y || x == z || y == z);
            s.push_back(x);
            s.push_back(y);
            s.push_back(z);
        }
    }
    // for (int i = 0; i < (int) s.size() && i <= 20; i ++) fprintf(stderr, "%d,", s[i]);
    // fprintf(stderr, "\n");
    for (int i = 0, v = u + 1; i < (int) s.size(); v += s[i], i ++) {
        fath[v] = u;
        gen_tree(v, s[i]);
    }
}

bool check() {
    f[1] = 0;
    for (int i = 2; i <= N; i ++) {
        f[1] += siz[i];
    }
    for (int i = 2; i <= N; i ++) {
        f[i] = f[fath[i]] + N - siz[i] * 2;
    }
    sort(f + 1, f + 1 + N);
    return unique(f + 1, f + 1 + N) - f - 1 != N;
}

int main(int argc, char** argv) {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand() % 0xffff);
    assert(argc >= 2);
    int T = atoi(argv[1]);
    assert(1 <= T && T <= 10);
    static char buf[100];
    sprintf(buf, "signal/signal%d.in", T);
    freopen(buf, "w", stdout);

    N = T == 1 ? 7 : 
        T == 2 ? 19 :
        T <= 4 ? 200 - 7 :
        T <= 6 ? 1000 - 1 :
        100000;
    int round = 0;
    do {
        fprintf(stderr, "gen:[%d]\n", ++ round);
        gen_tree(1, N);
    } while (check());
    for (int k = 1; k <= 5; k ++) {
        for (int i = 1; i <= N; i ++) {
            int j = rand() % i + 1;
            swap(f[i], f[j]);
        }
    }
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        printf("%lld\n", f[i]);
    }
    return 0;
}