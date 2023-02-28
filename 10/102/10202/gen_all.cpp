#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x101d);
int sid, pid;
char fn[1000];

const int MAX_N = 1000000 + 5;

int N, fa[MAX_N];

void gen_one(int N_, string Ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    
    N = N_;
    if (Ty == "bad") {
        int C = 8, v = 2;
        for (int i = 2; i <= N; i ++) fa[i] = 0;
        for (int k = 1; v <= N; k ++) {
            for (int i = 1; i <= C && v <= N; i ++) {
                fa[v] = 1, v += k;
            }
        }
        for (int i = 2; i <= N; i ++) {
            if (!fa[i]) fa[i] = i - 1;
        }
    } else if (Ty == "star") {
        for (int i = 2; i <= N; i ++) {
            fa[i] = 1;
            if (i > 10 && Rand() % 20 == 0) fa[i] = i - 1;
        }
    } else if (Ty == "starline") {
        for (int i = 2; i <= N; i ++) {
            fa[i] = i - 1;
            if (Rand() % 20 == 0) fa[i] = 1;
        }
    } else if (Ty == "line") {
        for (int i = 2; i <= N; i ++) {
            fa[i] = i - 1;
            if (i > 10 && Rand() % 20 == 1) {
                fa[i] = i - 1 - Rand() % 5;
            }
        }
    } else if (Ty == "rand") {
        for (int i = 2; i <= N; i ++) {
            fa[i] = Rand() % (i - 1) + 1;
        }
    } else if (Ty == "2gc") {
        fa[2] = 1;
        for (int i = 3, j; i <= N; i += 2) {
            j = Rand() % (i >> 1) + 1;
            fa[i] = j * 2 - 1;
            j = Rand() % (i >> 1) + 1;
            fa[i + 1] = j * 2;
        }
    } else {
        assert(0);
    }

    fprintf(f, "%d\n", N);
    for (int i = 2; i <= N; i ++) {
        assert(1 <= fa[i] && fa[i] <= i - 1);
        fprintf(f, "%d%c", fa[i], i < N ? ' ' : '\n');
    }
    fclose(f);

    sprintf(fn, "my-1.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    int n = 0;

    sid = 1, pid = 0;
    gen_one(1, "star");
    gen_one(2, "star");
    gen_one(3, "star");
    gen_one(4, "star");
    gen_one(4, "line");
    n = 10;
    gen_one(n, "star");
    gen_one(n, "starline");
    gen_one(n, "line");
    gen_one(n, "rand");
    gen_one(n, "2gc");

    sid = 2, pid = 0;
    n = 20;
    gen_one(n, "star");
    gen_one(n, "starline");
    gen_one(n, "line");
    gen_one(n, "rand");
    gen_one(n, "2gc");

    sid = 3, pid = 0;
    n = 2000;
    gen_one(n, "star");
    gen_one(n, "starline");
    gen_one(n, "line");
    gen_one(n, "rand");
    gen_one(n, "2gc");
    gen_one(n, "bad");

    sid = 4, pid = 0;
    n = 100000;
    gen_one(n, "star");
    gen_one(n, "starline");
    gen_one(n, "line");
    gen_one(n, "rand");
    gen_one(n, "2gc");
    gen_one(n, "bad");

    sid = 5, pid = 0;
    n = 1000000;
    gen_one(n, "star");
    gen_one(n, "starline");
    gen_one(n, "line");
    gen_one(n, "rand");
    gen_one(n, "2gc");
    gen_one(n, "bad");

    Rand.seed(233);
    sid = 0, pid = 0;
    gen_one(2e3, "starline");
    gen_one(1e5, "2gc");
    gen_one(1e6, "bad");

    return 0;
}