#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;
const int MAX_M = 2000000 + 5;

mt19937 Rand;
int N, M, Z;
struct Edge {
    int x, y, z;
} e[MAX_M];

void gen_write(int cid) {
    static char fn[100];
    sprintf(fn, "%d.in", cid);
    FILE *f = fopen(fn, "w");
    assert(1 <= N && N <= 1e6);
    assert(1 <= M && M <= 2e6);
    static int p[MAX_N];
    for (int i = 1; i <= N; i ++) {
        int j = Rand() % i + 1;
        j = i;
        p[i] = p[j], p[j] = i;
    }
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        assert(1 <= e[i].x && e[i].x <= N);
        assert(1 <= e[i].y && e[i].y <= N);
        assert(e[i].x != e[i].y);
        if (Rand() & 1) swap(e[i].x, e[i].y);
        fprintf(f, "%d %d %d\n", p[e[i].x], p[e[i].y], e[i].z);
    }
    fclose(f);
    sprintf(fn, "my-1.exe < %d.in > %d.ans", cid, cid);
    system(fn);
}
void gen_set_ans(int cid, int t) {
    if (cid == 1) N = 1e6, M = 2e6, Z = 1e5;
    else N = 2e5, M = 4e5, Z = 1e5;
    for (int i = 1; i <= M; i ++) {
        if (i <= t) {
            e[i].x = i + 1;
            e[i].y = Rand() % i + 1;
            e[i].z = i - 1;
        } else if (i < N) {
            e[i].x = i + 1;
            e[i].y = Rand() % (i - t) + t + 1;
            e[i].z = Rand() % Z;
            e[i].z += e[i].z >= t;
        } else {
            e[i].x = Rand() % (N - t) + t + 1;
            do e[i].y = Rand() % (N - t) + t + 1;
            while (e[i].y == e[i].x);
            e[i].z = Rand() % (Z + 1);
        }
    }
    gen_write(cid);
}

int main() {
    Rand.seed(8934);
    int cid = 0;
    gen_set_ans(++ cid, 100001);
    gen_set_ans(++ cid, 100000);
    gen_set_ans(++ cid, 99999);
    gen_set_ans(++ cid, 99998);
    gen_set_ans(++ cid, 50000);
    gen_set_ans(++ cid, 0);
    gen_set_ans(++ cid, 1);
    return 0;
}