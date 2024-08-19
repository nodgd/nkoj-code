#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11320);
int pid;
char fn[1000];

const int MAX_N = 100000 + 5;
const int MAX_M = 1000000 + 5;

void gen_one(int N, int M, string Ty = "") {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static int al[MAX_N], ar[MAX_N];
    static int qx[MAX_M], ql[MAX_M], qr[MAX_M], vis[MAX_M];

    for (int i = 1; i <= N; i ++) {
        al[i] = Rand() % M + 1;
        ar[i] = Rand() % M + 1;
        if (al[i] > ar[i]) swap(al[i], ar[i]);
        for (; Rand() % 3 || al[i] == ar[i]; ) {
            al[i] = min(al[i], (int)(Rand() % M + 1));
            ar[i] = max(ar[i], (int)(Rand() % M + 1));
        }
    }

    for (int i = 1; i <= M; i ++) vis[i] = 0;
    int l = 1, r = M, ll, rr;
    ll = (l + l + r) / 3, rr = (l + r + r + 2) / 3;
    for (int i = 1; i <= M; i ++) {
        if (M - i + 1 == rr - ll + 1) {
            l = ll, r = rr;
            ll = (l + l + r) / 3, rr = (l + r + r + 2) / 3;
        }
        do {
            if (l == ll && r == rr) {
                qx[i] = Rand() % (rr - ll + 1) + ll;
            } else if (Rand() % 2 && l < ll) {
                qx[i] = Rand() % (ll - l) + l;
            } else {
                qx[i] = Rand() % (r - rr) + rr + 1;
            }
        } while (vis[qx[i]]);
        assert(1 <= qx[i] && qx[i] <= M);
        assert(!vis[qx[i]]);
        vis[qx[i]] = 1;
        ql[i] = Rand() % N + 1;
        qr[i] = Rand() % N + 1;
        if (ql[i] > qr[i]) swap(ql[i], qr[i]);
        for (; Rand() % 3 == 0; ) {
            ql[i] = min(ql[i], (int)(Rand() % N + 1));
            qr[i] = max(qr[i], (int)(Rand() % N + 1));
        }
    }

    if (Ty == "A" || Ty == "AB") {
        shuffle(qx + 1, qx + 1 + M, Rand);
    }
    if (Ty == "B" || Ty == "AB") {
        for (int i = 1; i <= M; i ++) {
            ql[i] = 1, qr[i] = N;
        }
    }

    fprintf(f, "%d %d %d\n", N, M, pid);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d %d\n", al[i], ar[i]);
    }
    for (int i = 1; i <= M; i ++) {
        fprintf(f, "%d %d %d\n", qx[i], ql[i], qr[i]);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(5000, 5000);
    gen_one(16000, 200000, "AB");
    gen_one(100000, 1000000, "A");
    gen_one(16000, 200000, "B");
    gen_one(100000, 1000000, "B");
    gen_one(16000, 200000);
    gen_one(100000, 1000000);
    return 0;
}