#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11850);
int pid;
char fn[1000];

const int MAX_N = 500000 + 5;

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static int a[MAX_N * 3];
    if (pid % 3 == 1) {
        for (int i = 1; i <= N; i ++) {
            a[i] = a[i + N] = i;
        }
        shuffle(a + 1, a + 1 + N * 2, Rand);
    } else if (pid % 3 == 2) {
        for (int i = 1; i <= N; i ++) {
            a[i] = a[i + N] = i;
        }
        for (int i = 1; i * i <= N * 10; i ++) {
            int l = Rand() % N + 1;
            int r = Rand() % N + 1;
            if (l > r) swap(l, r);
            if (Rand() & 1) l += N, r += N;
            if (Rand() % 10 == 0) {
                shuffle(a + l, a + r + 1, Rand);
            } else {
                reverse(a + l, a + r + 1);
            }
        }
    } else {
        vector<int> b1, b2;
        for (int i = 1; i <= N / 2; i ++) {
            a[i] = a[i + N] = i;
        }
        for (int i = N / 2 + 1; i <= N; i ++) {
            if (b1.size() < N / 4 && Rand() % 2) {
                b1.push_back(i);
            } else {
                b2.push_back(i);
            }
        }
        shuffle(a + 1, a + 1 + N / 2, Rand);
        shuffle(a + 1 + N, a + 1 + N / 2 + N, Rand);
        shuffle(b1.begin(), b1.end(), Rand);
        shuffle(b2.begin(), b2.end(), Rand);
        for (int i = 0; i < N / 4; i ++) {
            a[N / 2 + i * 2 + 1] = b1[i];
            a[N / 2 + i * 2 + 2] = b1[i];
            a[N / 2 + i * 2 + 1 + N] = b2[i];
            a[N / 2 + i * 2 + 2 + N] = b2[i];
        }
        int k = Rand() % (N / 4) + N / 8;
        for (int i = 1; i <= k; i ++) {
            a[i + N * 2] = a[i];
        }
        for (int i = 1; i <= N * 2; i ++) {
            a[i] = a[i + k];
        }
    }

    static int c[MAX_N << 1];
    for (int i = 1; i <= N; i ++) c[i] = 0;
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N * 2; i ++) {
        assert(1 <= a[i] && a[i] <= N);
        assert(++ c[a[i]] <= 2);
        fprintf(f, "%d%c", a[i], i < N * 2 ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(20);

    gen_one(2000);
    gen_one(2000);
    gen_one(2000);

    gen_one(50000);
    gen_one(50000);
    gen_one(50000);

    gen_one(500000);
    gen_one(500000);
    gen_one(500000);
}