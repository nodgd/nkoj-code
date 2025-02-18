#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(39 - 2025 - 0x1c);
int sid, pid;
char fn[1000];

typedef unsigned long long u64;
const int MAX_N = 200000 + 5;

void gen_one(int N, int K, string Ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    static bitset<101> e[MAX_N];
    static int p[MAX_N];
    for (int x = 1; x <= N; x ++) {
        e[x].reset();
    }
    if (Ty == "none") {
        // 完全空的
    } else if (Ty == "dag") {
        // 按排列生成的完全DAG
        for (int i = 1; i <= N; i ++) p[i] = i;
        shuffle(p + 1, p + 1 + N, Rand);
        for (int x = 1; x <= N; x ++) {
            for (int i = 1; i <= K && i < x; i ++) {
                int y = x - i;
                if (p[x] < p[y]) {
                    e[x].set(y - x + K);
                } else {
                    e[y].set(x - y + K);
                }
            }
        }
    } else if (Ty == "level") {
        // 先把点划分成K层，然后连边
        for (int i = 1; i <= N; i ++) {
            p[i] = Rand() % (K >> 1) + 1;
        }
        for (int x = 1; x <= N; x ++) {
            for (int i = 1; i <= K && i < x; i ++) {
                int y = x - i;
                if (p[x] <= p[y]) {
                    e[x].set(y - x + K);
                }
                if (p[x] >= p[y]) {
                    e[y].set(x - y + K);
                }
            }
        }
    } else if (Ty == "full") {
        // 把边加满
        for (int x = 1; x <= N; x ++) {
            for (int i = 1; i <= K; i ++) {
                e[x].set(K - i);
                e[x].set(K + i);
            }
        }
    } else if (Ty == "rand1") {
        // 每条边生成的概率为 2/K
        for (int x = 1; x <= N; x ++) {
            for (int i = 1; i <= K && i < x; i ++) {
                if (Rand() % K < 2) e[x].set(K - i);
                if (Rand() % K < 2) e[x].set(K + i);
            }
        }
    } else if (Ty == "rand2") {
        // 每个点向左生成2~5条出边和入边
        for (int x = 1, y; x <= N; x ++) {
            int k1, k2;
            do {
                k1 = Rand() % 4;
                k2 = Rand() % 4;
            } while (k1 + k2 <= 1);
            for (int i = 1; i <= k1 && i < x; i ++) {
                do {
                    y = x - 1 - Rand() % K;
                } while (e[y][x - y + K]);
                e[y].set(x - y + K);
            }
            for (int i = 1; i <= k2 && i < x; i ++) {
                do {
                    y = x - 1 - Rand() % K;
                } while (e[x][y - x + K]);
                e[x].set(y - x + K);
            }
        }
    } else if (Ty == "grid") {
        // 网格图，每条边方向随机
        for (int x = 1; x <= N; x ++) {
            if (x % K != 1) {
                int y = x - 1;
                if (Rand() & 1) {
                    e[x].set(y - x + K);
                } else {
                    e[y].set(x - y + K);
                }
            }
            if (x > K) {
                int y = x - K;
                if (Rand() & 1) {
                    e[x].set(y - x + K);
                } else {
                    e[y].set(x - y + K);
                }
            }
        }
    } else if (Ty == "grid+") {
        // 比网格图稍微厉害点
        for (int x = 1, y; x <= N; x ++) {
            if ((y = x - 1) >= 1) {
                if (Rand() & 1) {
                    e[x].set(y - x + K);
                } else {
                    e[y].set(x - y + K);
                }
            }
            if ((y = x - K) >= 1) {
                if (Rand() & 1) {
                    e[x].set(y - x + K);
                } else {
                    e[y].set(x - y + K);
                }
            }
            if ((y = x - K / 2) >= 1) {
                if (Rand() & 1) {
                    e[x].set(y - x + K);
                } else {
                    e[y].set(x - y + K);
                }
            }
        }
    } else if (Ty == "circ") {
        // 造一个一个的环
        int u = 1, v = 1;
        for (int x = 2; x <= N; x ++) {
            if (x == N || Rand() % (K * 10) == 0) {
                e[x].set(u - x + K), u = x;
                e[v].set(x - v + K), v = x;
            } else if (x - v < K && x - u < K && Rand() % 3 == 0) {
                for (int i = 1; i <= K && i < x; i ++) {
                    if (Rand() % 3 == 0) e[x].set(K - i);
                }
            } else if (x - v < K && (x - u == K || Rand() % 2)) {
                e[x].set(u - x + K), u = x;
            } else {
                e[v].set(x - v + K), v = x;
            }
        }
    } else if (Ty == "circ+") {
        // 造一个一个的环
        int u = 1, v = 1;
        for (int x = 2; x <= N; x ++) {
            if (x == N || Rand() % (K / 3) == 0) {
                e[x].set(u - x + K), u = x;
                e[v].set(x - v + K), v = x;
            } else if (x - v < K && x - u < K && Rand() % 3 == 0) {
                for (int i = 1; i <= K && i < x; i ++) {
                    if (Rand() % 3 == 0) e[x].set(K - i);
                }
            } else if (x - v < K && (x - u == K || Rand() % 2)) {
                e[x].set(u - x + K), u = x;
            } else {
                e[v].set(x - v + K), v = x;
            }
        }
    } else {
        fprintf(stderr, "ERROR: else\n");
    }

    fprintf(f, "%d %d 0\n", N, K);
    for (int x = 1; x <= N; x ++) {
        u64 e1 = 0, e2 = 0;
        for (int i = 1; i <= K && i < x; i ++) {
            if (e[x - i][K + i]) e1 |= 1ull << i - 1;
            if (e[x][K - i]) e2 |= 1ull << i - 1;
        }
        fprintf(f, "%llu %llu\n", e1, e2);
    }
    fclose(f);
    
    sprintf(fn, "my-2.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);

    if (sid != 4) return;
    printf("translate...\n");
    sprintf(fn, "data/%d-%02d.in", sid, pid);
    f = fopen(fn, "w");
    sprintf(fn, "data/%d-%02d.out", sid, pid);
    FILE *fout = fopen(fn, "r");
    u64 ans = 0;
    fprintf(f, "%d %d 1\n", N, K);
    for (int x = 1; x <= N; x ++) {
        u64 e1 = 0, e2 = 0;
        for (int i = 1; i <= K && i < x; i ++) {
            if (e[x - i][K + i]) e1 |= 1ull << i - 1;
            if (e[x][K - i]) e2 |= 1ull << i - 1;
        }
        e1 ^= ans, e2 ^= ans;
        fprintf(f, "%llu %llu\n", e1, e2);
        fscanf(fout, "%llu", &ans);
    }
    fclose(f);
    sprintf(fn, "my-2.exe < data/%d-%02d.in > data/%d-%02d.ans", sid, pid, sid, pid);
    system(fn);
    sprintf(fn, "fc data\\%d-%02d.out data\\%d-%02d.ans", sid, pid, sid, pid);
    system(fn);
    sprintf(fn, "del data\\%d-%02d.ans", sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(2000, 50, "none");
    gen_one(2000, 50, "dag");
    gen_one(2000, 50, "level");
    gen_one(2000, 50, "full");
    gen_one(2000, 50, "rand1");
    gen_one(2000, 50, "rand2");
    gen_one(2000, 50, "grid");
    gen_one(2000, 50, "grid+");
    gen_one(2000, 50, "circ");
    gen_one(2000, 50, "circ+");

    sid = 2, pid = 0;
    gen_one(200000, 10, "none");
    gen_one(200000, 10, "dag");
    gen_one(200000, 10, "level");
    gen_one(200000, 10, "full");
    gen_one(200000, 10, "rand1");
    gen_one(200000, 10, "rand2");
    gen_one(200000, 10, "grid");
    gen_one(200000, 10, "grid+");
    gen_one(200000, 10, "circ");
    gen_one(200000, 10, "circ+");

    sid = 3, pid = 0;
    gen_one(200000, 50, "none");
    gen_one(200000, 50, "dag");
    gen_one(200000, 50, "level");
    gen_one(200000, 50, "full");
    gen_one(200000, 50, "rand1");
    gen_one(200000, 50, "rand2");
    gen_one(200000, 50, "grid");
    gen_one(200000, 50, "grid+");
    gen_one(200000, 50, "circ");
    gen_one(200000, 50, "circ+");

    sid = 4, pid = 0;
    gen_one(200000, 50, "none");
    gen_one(200000, 50, "dag");
    gen_one(200000, 50, "level");
    gen_one(200000, 50, "full");
    gen_one(200000, 50, "rand1");
    gen_one(200000, 50, "rand2");
    gen_one(200000, 50, "grid");
    gen_one(200000, 50, "grid+");
    gen_one(200000, 50, "circ");
    gen_one(200000, 50, "circ+");

    return 0;
}