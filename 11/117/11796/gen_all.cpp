#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11796);
int sid, pid;
char fn[1000];

void gen_one(int N, string Ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    
    int Q = min(N * 4, 200000);
    int Op = Ty == "A" ? 0 : 1;
    fprintf(f, "%d %d %d\n", N, Q, Op);
    if (Ty == "B") {
        vector<int> s(Q, 1);
        for (int i = Q + 1; i <= 2000000; i ++) {
            s[Rand() % Q] ++;
        }
        for (int i = Q - 1; i >= 0; i --) {
            int t = s[i], dx, dy;
            do {
                dx = Rand() % t + 1;
                dy = Rand() % t + 1;
            } while (1ll * dx * dy > t);
            t -= dx * dy;
            if (i) s[Rand() % i] += t;
            int xl, xr, yl, yr;
            xl = Rand() % (N - dx + 1) + 1;
            xr = xl + dx - 1;
            yl = Rand() % (N - dy + 1) + 1;
            yr = yl + dy - 1;
            fprintf(f, "%d %d %d %d\n", xl, xr, yl, yr);
        }
    } else {
        for (int i = 1; i <= Q; i ++) {
            int xl, xr, yl, yr;
            do {
                xl = Rand() % N + 1;
                xr = Rand() % N + 1;
                yl = Rand() % N + 1;
                yr = Rand() % N + 1;
            } while (xl > xr || yl > yr);
            fprintf(f, "%d %d %d %d\n", xl, xr, yl, yr);
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(4, "A");

    sid = 2, pid = 0;
    gen_one(50, "A");

    sid = 3, pid = 0;
    gen_one(5000, "A");

    sid = 4, pid = 0;
    gen_one(5000, "");

    sid = 5, pid = 0;
    gen_one(2e5, "B");

    sid = 6, pid = 0;
    gen_one(2e5, "A");

    sid = 7, pid = 0;
    gen_one(2e5, "");
    return 0;
}