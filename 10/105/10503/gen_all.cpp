#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x10503);
int sid, pid;
char fn[1000];

const int MAX_N = 200000 + 5;
const int P = 998244353;

void gen_one(int N, int Q, string Ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    N -= ~N & 1;
    fprintf(f, "%d %d\n", N, Q);
    static int fath[MAX_N], scnt[MAX_N];
    for (int i = 1; i <= N; i ++) scnt[i] = 0;
    if (Ty == "A") {
        for (int i = 2; i <= N; i += 2) {
            int j = Rand() % (i - 1) + 1;
            fath[i] = fath[i + 1] = j;
        }
    } else if (Ty == "B") {
        int n1 = (1 << 16) - 1;
        for (int i = 2; i <= N; i ++) {
            if (i <= n1) {
                fath[i] = i >> 1;
            } else {
                int j = (i - n1 - 1) % 10 + 1;
                if (j == 1) {
                    fath[i] = i - 1;
                    if (Rand() % 500 == 0) {
                        do {
                            fath[i] = Rand() % (i - 1) + 1;
                        } while (fath[i] < n1 || scnt[fath[i]] + 2 > 10);
                    }
                } else if (j == 2) {
                    fath[i] = fath[i - 1];
                } else {
                    fath[i] = i - j + 1;
                }
            }
            scnt[fath[i]] ++;
        }
    } else if (Ty == "C") {
        for (int i = 2; i <= N; i ++) {
            fath[i] = 1;
        }
    } else {
        for (int i = 2; i <= N; i += 2) {
            int j = Rand() % (i - 1) + 1;
            if (Rand() % 3 == 0) j = Rand() % min(i - 1, 7) + 1;
            scnt[j] += 2;
        }
        for (int i = 2, j; i <= N; i ++) {
            if (Rand() % 5003 == 0) {
                do {
                    j = Rand() % (i - 1) + 1;
                } while (!scnt[j]);
            } else {
                for (j = i - 1; !scnt[j]; j --);
            }
            fath[i] = j;
            scnt[j] --;
        }
    }

    static int max_s, max_d, dep[MAX_N];
    for (int i = 1; i <= N; i ++) {
        scnt[i] = dep[i] = 0;
    }
    for (int i = 2; i <= N; i ++) {
        assert(1 <= fath[i] && fath[i] < i);
        scnt[fath[i]] ++;
        dep[i] = dep[fath[i]] + 1;
    }
    max_s = max_d = 0;
    for (int i = 1; i <= N; i ++) {
        assert(~scnt[i] & 1);
        max_s = max(max_s, scnt[i]);
        max_d = max(max_d, dep[i]);
    }
    fprintf(stderr, "sid=%d, pid=%d, max_s=%d, max_d=%d\n", sid, pid, max_s, max_d);

    for (int i = 2; i <= N; i ++) {
        fprintf(f, "%d%c", fath[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        int w = Rand() % (P + 1);
        if (Rand() % 10 == 0) {
            w = Rand() % 3, w = w < 2 ? w : P;
        }
        fprintf(f, "%d%c", w, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= Q; i ++) {
        int x = Rand() % N + 1, w;
        if (Rand() % 4) {
            for (int j = 1; j <= 2; j ++) {
                w = Rand() % N + 1;
                x = max(x, w);
            }
        }
        w = Rand() % (P + 1);
        if (Rand() % 11 == 0) {
            w = Rand() % 3, w = w < 2 ? w : P;
        }
        fprintf(f, "%d %d\n", x, w);
    }
    fclose(f);

}

int main() {
    sid = 1, pid = 0;
    gen_one(100, 100, "");

    sid = 2, pid = 0;
    gen_one(2e5, 5e4, "A");
    
    sid = 3, pid = 0;
    gen_one(2e5, 5e4, "B");
    
    sid = 4, pid = 0;
    gen_one(2e5, 5e4, "C");

    sid = 5, pid = 0;
    gen_one(2e5, 5e4, "");

    return 0;
}