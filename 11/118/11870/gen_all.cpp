#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11870);
int sid, pid;
char fn[1000];

const int MAX_N = 10000 + 5;

void gen_one(int N) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    static int C, a[MAX_N];
    int A = 1e9;

    if (pid % 5 == 1) {
        for (int i = 1; i <= N; i ++) a[i] = Rand() % (A / N) + 1;
        for (int i = 1; i <= N; i ++) a[i] += a[i - 1];
        C = Rand() % (A / N * 4) + 1;
    } else if (pid % 5 == 2) {
        for (int i = 1; i <= N; i ++) a[i] = Rand() % (A / N) + 1;
        sort(a + 1, a + 1 + N);
        for (int i = 1; i <= N; i ++) a[i] += a[i - 1];
        C = Rand() % (A / N * 4) + 1;
    } else if (pid % 5 == 3) {
        for (int i = 1; i <= N; i ++) a[i] = Rand() % (A / N) + 1;
        sort(a + 1, a + 1 + N, greater<int>());
        for (int i = 1; i <= N; i ++) a[i] += a[i - 1];
        C = Rand() % (A / N * 4) + 1;
    } else if (pid % 5 == 4) {
        set<int> sa;
        for (int i = 1; i <= N; i ++) {
            do {
                a[i] = 1;
                for (; a[i] * 2 + 1 <= A && Rand() % 9; ) {
                    a[i] = a[i] * 2 + Rand() % 2;
                }
            } while (sa.count(a[i]));
            sa.insert(a[i]);
        }
        sort(a + 1, a + 1 + N);
        C = Rand() % a[N + 3 >> 2] + 1;
    } else {
        set<int> sa;
        for (int i = 1; i <= N; i ++) {
            do {
                a[i] = A - Rand() % (A / 2);
                for (; a[i] > 1 && Rand() % 7; ) {
                    a[i] >>= 1;
                }
            } while (sa.count(a[i]));
            sa.insert(a[i]);
        }
        sort(a + 1, a + 1 + N);
        C = Rand() % a[N + 3 >> 2] + 1;
    }
    for (; Rand() % 3; C >>= 1);

    sort(a + 1, a + 1 + N);
    for (int i = 2; i <= N; i ++) {
        assert(a[i - 1] < a[i]);
    }
    assert(0 <= a[1] && a[N] <= A);
    assert(0 <= C && C <= A);
    shuffle(a + 1, a + 1 + N, Rand);
    fprintf(f, "%d %d\n", N, C);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }

    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(1), gen_one(2);
    for (int i = 1; i <= 8; i ++) {
        gen_one(10);
    }

    sid = 2, pid = 0;
    for (int i = 1; i <= 5; i ++) {
        gen_one(50);
    }

    sid = 3, pid = 0;
    for (int i = 1; i <= 5; i ++) {
        gen_one(800);
    }
    
    sid = 4, pid = 0;
    for (int i = 1; i <= 5; i ++) {
        gen_one(10000);
    }

    return 0l;
}