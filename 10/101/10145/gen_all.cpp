#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x230118d + 1);
int pid;
char fn[100];

typedef long long i64;
const int MAX_N = 200000 + 5;
const int P = 1000000007;

int N, M, K;
i64 sum;
int a[MAX_N], p[MAX_N];
pair<int,int> e[MAX_N];

void gen_one(int N_, int M_, int K_, string ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, M = M_, K = K_;
    fprintf(f, "%d %d %d\n", N, M, K);

    int A = 1e9;
    sum = 0;
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % A + 1;
        if (ty == "eq") {
            a[i] = a[1];
        } else {
            while (i == N && (sum + a[i]) % P == 0) {
                a[i] = Rand() % A + 1;
            }
        }
        sum += a[i];
    }
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }

    int k = Rand() % (N / 4) + 1;
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (i > N * 0.25) j = k;
        if (i > N * 0.50) j = i - 1 - Rand() % 5;
        if (i > N * 0.75) j = Rand() % (i - 1) + 1;
        e[i - 1] = make_pair(i, j);
    }
    for (int i = 1; i <= N; i ++) {
        p[i] = i;
    }
    shuffle(p + 1, p + 1 + N, Rand);
    shuffle(e + 1, e + N, Rand);
    for (int i = 1; i < N; i ++) {
        int x = e[i].first, y = e[i].second;
        if (Rand() & 1) swap(x, y);
        fprintf(f, "%d %d\n", x, y);
    }

    for (int i = 1; i <= M; i ++) {
        int x = Rand() % N + 1;
        int y = Rand() % A + 1;
        while ((sum - a[x] + y) % P == 0) {
            y = Rand() % A + 1;
        }
        fprintf(f, "%d %d\n", x, y);
        sum = sum - a[x] + y;
        a[x] = y;
    }
    fclose(f);
    
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(2e4, 0, 1, "eq");
    gen_one(2e5, 0, 1, "eq");
    gen_one(2e4, 0, 4, "eq");
    gen_one(2e5, 0, 5, "eq");
    gen_one(2e5, 0, 5, "");
    gen_one(2e5, 0, 5, "");

    gen_one(2000, 1000, 2, "");
    gen_one(2000, 1000, 3, "");
    gen_one(2000, 1000, 4, "");
    gen_one(2000, 1000, 4, "");
    gen_one(2000, 1000, 5, "");
    gen_one(2000, 1000, 5, "");

    gen_one(2e5, 1e5, 2, "");
    gen_one(2e5, 1e5, 2, "");
    gen_one(2e5, 1e5, 3, "");
    gen_one(2e5, 1e5, 3, "");
    gen_one(2e5, 1e5, 4, "");
    gen_one(2e5, 1e5, 4, "");
    gen_one(2e5, 1e5, 5, "");
    gen_one(2e5, 1e5, 5, "");
    return 0;
}