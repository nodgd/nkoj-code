#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x107d);
int pid;
char fn[1000];

const int MAX_N = 200000 + 5;

int N, Q;
int op[MAX_N];

void gen_one(int N_, int Q_, string Ty = "") {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, Q = Q_;
    int P = 1e8;
    if (Ty == "<=2") {
        N -= ~N & 1;
        for (int i = 1; i <= N; i ++) {
            op[i] = i & 1 ? 1 : 2;
        }
    } else {
        int n, len = 1, pos = 0;
        static int fath[MAX_N << 2];
        static vector<int> son[MAX_N << 2];
        for (int i = 1; i <= N; i ++) son[i].clear();
        int la = 1;
        for (int &i = n = 2; len <= N - 2; i ++) {
            int &j = fath[i];
            if (Ty == "rand") {
                j = Rand() % (i - 1) + 1;
            } else {
                j = la;
                if (Rand() % (int)sqrt(N / 3) == 0) {
                    j = Rand() % (i - 1) + 1;
                }
                if (i - la > 5 && Rand() % 3 == 0) la = i;
            }
            int d = 0;
            if (j != 1 && son[j].size() == 1) d += 2;
            if (son[j].size() >= 1) d += 2;
            if (len + d <= N) {
                len += d;
                son[j].push_back(i);
            }
        }
        function<void(int)> dfs = [&] (int u) {
            shuffle(son[u].begin(), son[u].end(), Rand);
            if (u != 1 && son[u].size() > 1) op[++ pos] = 3;
            if (son[u].size() == 0) op[++ pos] = 1;
            for (int v: son[u]) {
                dfs(v);
                if (v != son[u].back()) op[++ pos] = 2;
            }
            if (u != 1 && son[u].size() > 1) op[++ pos] = 4;
        };
        dfs(1);
        // printf("pid=%d, n=%d, len=%d, pos=%d\n", pid, n, len, pos);
        assert(len == pos);
        N = len;
    }
    fprintf(f, "%d %d\n", N, Q);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d", op[i]);
        int p1, p2, p3;
        if (op[i] == 1) {
            do {
                p1 = Rand() % (P + 1);
                if (Rand() % 100 == 0) p1 = 0;
                p2 = Rand() % (P + 1);
                if (Rand() % 100 == 0) p2 = 0;
            } while (p1 + p2 == 0);
            fprintf(f, " %d %d", p1, p2);
        } else if (op[i] == 2) {
            do {
                p1 = Rand() % (P + 1);
                if (Rand() % 100 == 0) p1 = 0;
                p2 = Rand() % (P + 1);
                if (Rand() % 100 == 0) p2 = 0;
                p3 = Rand() % (P + 1);
                if (Rand() % 100 == 0) p3 = 0;
            } while (p1 + p2 + p3 == 0);
            fprintf(f, " %d %d %d", p1, p2, p3);
        }
        fprintf(f, "\n");
    }
    for (int i = 1; i <= Q; i ++) {
        int x, p1, p2, p3;
        do {
            x = Rand() % N + 1;
        } while (op[x] > 2);
        if (op[x] == 1) {
            do {
                p1 = Rand() % (P + 1);
                if (Rand() % 100 == 0) p1 = 0;
                p2 = Rand() % (P + 1);
                if (Rand() % 100 == 0) p2 = 0;
            } while (p1 + p2 == 0);
            fprintf(f, "%d %d %d\n", x, p1, p2);
        } else {
            do {
                p1 = Rand() % (P + 1);
                if (Rand() % 100 == 0) p1 = 0;
                p2 = Rand() % (P + 1);
                if (Rand() % 100 == 0) p2 = 0;
                p3 = Rand() % (P + 1);
                if (Rand() % 100 == 0) p3 = 0;
            } while (p1 + p2 + p3 == 0);
            fprintf(f, "%d %d %d %d\n", x, p1, p2, p3);
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    pid = 0;
    // 1
    gen_one(2e5, 0);
    // 2-6
    gen_one(1500, 1500);
    gen_one(2000, 2000);
    gen_one(2300, 2300);
    gen_one(2700, 2700);
    gen_one(3000, 3000);
    // 7-10
    gen_one(1.0e5, 1.0e5, "<=2");
    gen_one(1.3e5, 1.3e5, "<=2");
    gen_one(1.6e5, 1.6e5, "<=2");
    gen_one(2.0e5, 2.0e5, "<=2");
    // 11-15
    gen_one(1.0e5, 1.0e5, "rand");
    gen_one(1.3e5, 1.3e5, "rand");
    gen_one(1.6e5, 1.6e5, "rand");
    gen_one(1.8e5, 1.8e5, "rand");
    gen_one(2.0e5, 2.0e5, "rand");
    // 16-20
    gen_one(1.0e5, 1.0e5);
    gen_one(1.3e5, 1.3e5);
    gen_one(1.6e5, 1.6e5);
    gen_one(1.8e5, 1.8e5);
    gen_one(2.0e5, 2.0e5);

    pid = 100;
    gen_one(2e5, 2e5, "<=2");
    gen_one(2e5, 2e5, "rand");

    return 0;
}