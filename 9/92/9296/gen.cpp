#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9296);

int sid, pid;
char fn[100];

const int MAX_N = 500000 + 5;
const int MAX_M = 1000000 + 5;
int N, M;
int E, C, s[MAX_N];
struct Edge {
    int x, y, z;
} e[MAX_M];

void gen_validator() {
    for (int i = 1; i <= N; i ++) s[i] = 0;
    for (int i = 1; i <= M; i ++) {
        s[e[i].x] += e[i].z;
        s[e[i].y] += e[i].z;
    }
    for (int i = 1; i <= N; i ++) assert(s[i] & 1);
}
void gen_write() {
    gen_validator();
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d\n", N, M);
    shuffle(e + 1, e + 1 + M, Rand);
    for (int i = 1; i <= M; i ++) {
        fprintf(f, "%d %d %d\n", e[i].x, e[i].y, e[i].z);
    }
    fclose(f);
    
    sprintf(fn, "data/%d-%02d.out", sid, pid);
    f = fopen(fn, "w");
    fclose(f);
    fprintf(stderr, "%s  N=%d,M=%d\n", fn, N, M);
}

void add_edge(int x, int y, int z) {
    e[++ E] = (Edge) {x, y, z};
    if (z == 1) {
        C += s[x] & 1 ? -1 : 1;
        s[x] ^= 1;
        C += s[y] & 1 ? -1 : 1;
        s[y] ^= 1;
    }
    // fprintf(stderr, "        add_edge %d,%d,%d   %d,%d,C=%d\n", x, y, z, s[x], s[y], C);
}
void gen_rand(int big_deg = 0) {
    // fprintf(stderr, "gen_rand: N=%d, M=%d big_deg=%d\n", N, M, big_deg);
    assert(~N & 1);
    for (int i = 1; i <= N; i ++) s[i] = 0;
    E = 0, C = 0;
    vector<int> b, p;
    for (int i = 1; i <= min(5, N); i ++) {
        int x = Rand() % N + 1;
        b.push_back(x);
    }
    for (; E < M; ) {
        int x, y, z;
        if ((M - E) * 2 <= N - C) break;
        x = Rand() % N + 1;
        y = Rand() % N + 1;
        z = Rand() % 2 + 1;
        if (big_deg && Rand() % 5) {
            x = b[Rand() % (int)b.size()];
        }
        if ((M - E) * 2 == N - C + 2) z = 2;
        add_edge(x, y, z);
    }
    // fprintf(stderr, "    M=%d, E=%d, C=%d\n", M, E, C);
    for (int i = 1; i <= N; i ++) {
        if (~s[i] & 1) p.push_back(i);
    }
    shuffle(p.begin(), p.end(), Rand);
    for (int i = 0; i < (int) p.size(); i += 2) {
        add_edge(p[i], p[i + 1], 1);
    }
    assert(C == N);
    assert(M == E);
    gen_write();
}
void gen_circle(int k = 1) {
    // fprintf(stderr, "gen_circle\n");
    assert(~N & 1);
    assert(M == N);
    static int p[MAX_N], q[MAX_N];
    for (int i = 1; i <= N; i ++) {
        s[i] = 0, p[i] = i, q[i] = 0;
    }
    shuffle(p + 1, p + 1 + N, Rand);
    for (int i = 1, j; i <= k; i ++) {
        do {
            j = Rand() % N + 1;
            j += j & 1;
            if (i == 1) j = N;
        } while (q[j]);
        q[j] = 1;
    }
    int j = 1;
    E = 0, C = 0;
    for (int i = 1; i <= N; i ++) {
        if (!q[i]) {
            add_edge(p[i], p[i + 1], i % 2 + 1);
        } else {
            add_edge(p[i], p[j], i % 2 + 1);
            j = i + 1;
        }
    }
    gen_write();
}
void gen_tree(int star = 0) {
    // fprintf(stderr, "gen_tree\n");
    assert(~N & 1);
    assert(M == N - 1);
    static int p[MAX_N];
    for (int i = 1; i <= N; i ++) {
        p[i] = i, s[i] = 0;
    }
    shuffle(p + 1, p + 1 + N, Rand);
    E = 0, C = 0;
    add_edge(p[1], p[2], 1);
    for (int i = 2; i <= M; i += 2) {
        int x = Rand() % i + 1;
        if (i < M * 0.3) x = i;
        if (star) x = 1;
        add_edge(p[x], p[i + 1], 1);
        add_edge(p[x], p[i + 2], 1);
    }
    gen_write();
}

int main() {
    // sub1
    sid = 1, pid = 0;
    N = 2, M = 1;
    gen_rand();
    N = 10, M = 5;
    gen_rand();
    N = 2, M = 15;
    gen_rand(), gen_rand();
    N = 10, M = 15;
    for (int i = 1; i <= 3; i ++) gen_rand();
    for (int i = 1; i <= 2; i ++) gen_rand(1);
    N = 10, M = N - 1;
    for (int i = 1; i <= 2; i ++) gen_tree();
    N = 10, M = N;
    for (int i = 1; i <= 5; i += 2) gen_circle(i);

    // sub2
    sid = 2, pid = 0;
    N = 1000, M = 3000;
    for (int i = 1; i <= 3; i ++) gen_rand();
    for (int i = 1; i <= 2; i ++) gen_rand(1);
    N = 1000, M = N - 1;
    for (int i = 1; i <= 2; i ++) gen_tree();
    gen_tree(1);
    N = 1000, M = N;
    for (int i = 1; i <= 11; i += 5) gen_circle(i);

    // sub3
    sid = 3, pid = 0;
    N = 2, M = N - 1;
    gen_tree();
    N = 4, M = N - 1;
    gen_tree();
    N = 10, M = N - 1;
    gen_tree();
    N = 1000, M = N - 1;
    gen_tree();
    N = 100000, M = N - 1;
    for (int i = 1; i <= 2; i ++) gen_tree();
    gen_tree(1);

    // sub4
    sid = 4, pid = 0;
    N = 2, M = N;
    gen_circle();
    N = 4, M = N;
    gen_circle();
    N = 10, M = N;
    gen_circle();
    N = 1000, M = N;
    gen_circle(Rand() % (N / 2) + 1);
    N = 100000, M = N;
    for (int i = 1; i <= 11; i += 5) gen_circle(i);
    for (int i = 1; i <= 2; i ++) gen_circle(Rand() % (N / 2) + 1);
    gen_circle(N / 2);

    // sub5
    sid = 5, pid = 0;
    N = 2, M = 1000000;
    gen_rand();
    N = 20, M = 1000000;
    gen_rand();
    N = 500000, M = N / 2;
    gen_rand();
    N = 500000, M = N;
    gen_rand();
    N = 500000, M = 1000000;
    for (int i = 1; i <= 2; i ++) gen_rand();
    for (int i = 1; i <= 2; i ++) gen_rand(1);
    N = 500000, M = N - 1;
    gen_tree();
    gen_tree(1);
    N = 500000, M = N;
    gen_circle(Rand() % (N / 2) + 1);
    gen_circle(N / 2);
    for (int i = 1; i <= 5; i += 2) gen_circle(i);

    return 0;
}