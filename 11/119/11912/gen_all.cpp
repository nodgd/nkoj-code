#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11912);
int sid, pid;
char fn[1000];

const int MAX_N = 1 << 17 | 5;

void gen_one(int K, int D) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    static char s[MAX_N], q[MAX_N];
    int T = 100;
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int c[3] = {}, d, k;
        for (d = D; d > 0 && Rand() % 5 == 0; d --);
        for (k = K; k > 1 && Rand() % 5 == 0; k --);
        d = min(d, (1 << k) - 1);

        memset(q, 0, sizeof(q));
        for (int i = 1, j; i <= d; i ++) {
            do {
                int x = Rand() % k;
                int y = Rand() % (1 << x);
                j = 1 << x | y;
            } while (q[j]);
            q[j] = 1;
        }
        s[1] = Rand() % 3;
        for (int i = 1; i < 1 << k; i ++) {
            int x = s[i], y = (s[i] + 1) % 3;
            if (q[i]) y = x;
            if (Rand() % 2) swap(x, y);
            s[i << 1] = x;
            s[i << 1 | 1] = y;
        }
        for (int i = 1 << k; i < 1 << k + 1; i ++) {
            c[s[i]] ++;
        }
        fprintf(f, "%d %d %d %d\n", c[2], c[1], c[0], d);
    }
    fclose(f);
    sprintf(fn, "ljr.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(3, 5);

    sid = 2, pid = 0;
    gen_one(4, 5);

    sid = 3, pid = 0;
    gen_one(6, 1);

    sid = 4, pid = 0;
    gen_one(10, 2);
    gen_one(10, 2);

    sid = 5, pid = 0;
    gen_one(15, 0);
    gen_one(15, 0);

    sid = 6, pid = 0;
    gen_one(15, 5);
    gen_one(15, 5);
    gen_one(15, 5);
}