#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x125c);
int sid, pid;
char fn[1000];

void gen_one() {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *fin = fopen(fn, "w");

    static int T, N, n[100 + 5], b[500000 + 5];
    if (sid == 1) {
        T = 100;
        for (int i = 1; i <= T; i ++) n[i] = 10;
    } else {
        T = 100;
        if (sid == 2) T = pid == 1 ? 100 : 50;
        else T = pid == 1 ? 100 : pid <= 2 ? 10 : pid <= 4 ? 2 : 1;
        for (int i = 1; i <= T; i ++) n[i] = 0;
        int sn = sid <= 3 ? 5000 : sid == 4 ? 1e5 : 1e6;
        for (int i = 1, j; i <= sn; i ++) {
            while (1) {
                j = Rand() % T + 1;
                if (Rand() % 2) j = min(j, (int)(Rand() % T + 1));
                if (sid == 2 && n[j] < 100) break;
                if (sid == 5 && n[j] < 5e5) break;
                if (sid == 3 || sid == 4) break;
            }
            n[j] ++;
        }
        shuffle(n + 1, n + 1 + T, Rand);
    }
    fprintf(fin, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        N = n[tid];
        int B = 1e9;
        fprintf(fin, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            if (i > N >> 1) B = 10;
            b[i] = Rand() % (B + 1);
        }
        if (tid == 1) {
            shuffle(b + 1, b + 1 + N, Rand);
        } else if (tid == 2) {
            shuffle(b + 1, b + 1 + N, Rand);
            for (int i = 1; i <= N; i ++) b[i] += b[i] & 1;
        } else if (tid == 3) {
            sort(b + 1, b + 1 + min(N, N / 2 + 100));
        } else if (tid == 4) {
            shuffle(b + 1, b + 1 + N, Rand);
            for (int i = 1; i <= N; i ++) b[i] -= ~b[i] & 1, b[i] = max(b[i], 0);
        } else {
            for (int i = 1; i <= 20; i ++) {
                int l, r;
                do {
                    l = Rand() % N + 1;
                    r = Rand() % N + 1;
                    if (l > r) swap(l, r);
                } while (r - l > N / 10);
                shuffle(b + l, b + r + 1, Rand);
            }
        }
        for (int i = 1; i <= N; i ++) {
            fprintf(fin, "%d%c", b[i], i < N ? ' ' : '\n');
        }
    }

    fclose(fin);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(), gen_one();

    sid = 2, pid = 0;
    gen_one(), gen_one();

    sid = 3, pid = 0;
    gen_one(), gen_one(), gen_one();
    gen_one(), gen_one(), gen_one();

    sid = 4, pid = 0;
    gen_one(), gen_one(), gen_one();
    gen_one(), gen_one(), gen_one();

    sid = 5, pid = 0;
    gen_one(), gen_one();
    gen_one(), gen_one();

    return 0;
}