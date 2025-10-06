#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12349);
int sid, pid;
char fn[1000];

const int MAX_N = 100000 + 5;

void gen_one(int N, string Tr) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *fin = fopen(fn, "w");

    int A = 100;
    int Q = 1e5;
    int D = 0;
    fprintf(fin, "%d\n", N);
    static int d[MAX_N], f[MAX_N], q[MAX_N];
    d[1] = 0;
    for (int i = 2, j; i <= N; i ++) {
        if (Tr == "line") j = i - 1;
        if (Tr == "zhua") j = Rand() % 200 ? i - 1 : 1;
        if (Tr == "heap") j = i >> 1;
        if (Tr == "high") j = i - 1 - Rand() % 5, j = max(j, 1);
        if (Tr == "star") j = Rand() % 16 + 1, j = min(j, i - 1);
        if (Tr == "rand") {
            do j = Rand() % 50 ? i - 1 : Rand() % (i - 1) + 1; 
            while (sid == 3 && d[j] >= 20);
        }
        if (sid == 1) j = 1;
        f[i] = j, d[i] = d[j] + 1, D = max(D, d[i]);
        if (sid == 3) assert(d[i] <= 20);
        fprintf(fin, "%d%c", j, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        int x = max(Rand() % (A + 1), Rand() % (A + 1));
        fprintf(fin, "%d%c", x, i < N ? ' ' : '\n');
    }

    fprintf(fin, "%d\n", Q);
    int q2 = sid == 4 || sid == 6 ? 1 : 2;
    int q3 = sid == 4 || sid == 5 ? min(Q, 5) : Q / 3;
    for (int i = 1; i <= Q; i ++) q[i] = Rand() % q2 + 1;
    if (q3 > 5) {
        for (int i = 1, j; i <= q3; i ++, q[j] = 3) {
            do j = Rand() % Q + 1; while (q[j] == 3);
            if (i == 1) j = Q;
        }
    } else {
        for (int i = q3, j = N, jj; i >= 1; i --) {
            printf("j=%d\n", j);
            q[j] = 3;
            do jj = min(Rand() % (j - 1) + 1, min(Rand() % (j - 1) + 1, min(Rand() % (j - 1) + 1, min(Rand() % (j - 1) + 1, Rand() % (j - 1) + 1)))); 
            while (jj < i);
            j = jj;
        }
    }
    static int cnt[MAX_N], ver[MAX_N], nv;
    nv = 0;
    for (int i = 0; i <= N; i ++) cnt[i] = 0;
    for (int i = 1; i <= N; i ++) cnt[d[i]] ++;
    for (int i = 1; i <= Q; i ++) {
        int x, y, t;
        if (q[i] == 1) {
            x = 1, y = 0;
            for (int j = 1; j <= 20; j ++) {
                t = Rand() % D + 1;
                if (cnt[x] < cnt[t]) x = t;
            }
            if (Rand() % 20 == 0) x = Rand() % (N - 1) + 1;
            for (int j = 1; j <= 20; j ++) {
                t = Rand() % min(x, D);
                if (cnt[y] > cnt[t] && cnt[t]) y = t;
            }
            assert(0 <= y && y < x && x < N);
            fprintf(fin, "%d %d %d\n", q[i], x, y);
            cnt[y] += cnt[x], cnt[x] = 0;
        } else if (q[i] == 2) {
            x = 1, y = Rand() % A + 1;
            for (int j = 1; j <= 20; j ++) {
                t = Rand() % N + 1;
                if (cnt[d[x]] > cnt[d[t]]) x = t;
            }
            fprintf(fin, "%d %d %d\n", q[i], x, y);
            cnt[d[x]] ++, ver[nv ++] = x;
        } else {
            x = Rand() % N + 1;
            if (nv && Rand() % 3) x = ver[Rand() % nv];
            if (q3 > 5) {
                for (int j = 1; j <= 5; j ++) {
                    t = Rand() % N + 1;
                    if (cnt[d[x]] < cnt[d[t]]) x = t;
                }
            } else {
                for (int j = 1; !cnt[d[x]]; j ++) {
                    t = Rand() % N + 1;
                    if (cnt[d[x]] < cnt[d[t]]) x = t;
                }
            }
            fprintf(fin, "%d %d\n", q[i], x);
        }
    }
    fclose(fin);
    int t1 = 0, t2 = 0;
    t1 -= clock();
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
    t1 += clock();
    // t2 -= clock();
    // sprintf(fn, "std2.exe < data/%d-%02d.in > data/%d-%02d.ans", sid, pid, sid, pid);
    // system(fn);
    // t2 += clock();
    // sprintf(fn, "fc data\\%d-%02d.out data\\%d-%02d.ans", sid, pid, sid, pid);
    // system(fn);
    // printf("t1=%d, t2=%d\n", t1, t2);
}

int main() {
    sid = 1, pid = 0;
    gen_one(1e5, "zhua");

    sid = 2, pid = 0;
    gen_one(20, "zhua");

    sid = 3, pid = 0;
    gen_one(1e5, "star");
    gen_one(1e5, "heap");

    sid = 4, pid = 0;
    gen_one(1e5, "high");

    sid = 5, pid = 0;
    gen_one(1e5, "line");

    sid = 6, pid = 0;
    gen_one(1e5, "star");

    sid = 7, pid = 0;
    gen_one(1e5, "heap");
    gen_one(1e5, "rand");
    gen_one(1e5, "zhua");
    return 0;
}