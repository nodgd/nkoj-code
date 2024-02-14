#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x1085d);
int sid, pid;
char fn[1000];

const int MAX_N = 500000 + 5;

// Ty[0]: _aA: a排序
// Ty[1]: _bB: b排序
// Ty[2]: _q: 是否只有一次询问
// Ty[3]: _vV: 值域
void gen_one(int N, int M, string Ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    if (!sid) sprintf(fn, "rectangles%d.in", pid);
    FILE *f = fopen(fn, "w");

    static int a[MAX_N], b[MAX_N], q[MAX_N];
    int VL = -1e9, VR = 1e9;
    if (Ty[3] == 'V') {
        VL = -1e7;
    } else if (Ty[3] == 'v') {
        VR = 1e7;
    }

    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % (VR - VL + 1) + VL;
    }
    if (Ty[0] == 'A') {
        sort(a + 1, a + 1 + N);
    } else if (Ty[0] == 'a') {
        sort(a + 1, a + 1 + N, greater<int>());
    }

    for (int i = 1; i <= M; i ++) {
        b[i] = Rand() % (VR - VL + 1) + VL;
    }
    if (Ty[1] == 'B') {
        sort(b + 1, b + 1 + M);
    } else if (Ty[1] == 'b') {
        sort(b + 1, b + 1 + M, greater<int>());
    }

    int Q = N + M - 2;
    for (int i = 1; i <= N - 1; i ++) {
        q[i] = 1;
    }
    for (int i = 1; i <= M - 1; i ++) {
        q[N - 1 + i] = 3;
    }
    shuffle(q + 1, q + 1 + Q, Rand);
    if (Ty[2] == 'q') {
        for (int i = 1; i < Q; i ++) {
            q[i] &= 2;
        }
    }

    int n = 1, m = 1;
    fprintf(f, "%d\n", Q);
    fprintf(f, "%d %d\n", a[1], b[1]);
    for (int i = 1; i <= Q; i ++) {
        int v = q[i] & 2 ? b[++ m] : a[++ n];
        fprintf(f, "%d %d\n", q[i], v);
    }
    fclose(f);

    int clk = clock();
    sprintf(fn, "std2.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    if (!sid) sprintf(fn, "std2.exe < rectangles%d.in > rectangles%d.ans", pid, pid);
    system(fn);
    clk = clock() - clk;
    fprintf(stderr, "sid=%d,pid=%d, N=%d,M=%d,Ty=%s, clk=%d\n", sid, pid, N, M, Ty.c_str(), clk);
}

int main() {
    sid = 1, pid = 0;
    gen_one(2, 1, "____");
    gen_one(1, 2, "____");
    gen_one(1, 10, "____");
    gen_one(10, 1, "____");
    
    gen_one(2500, 2500, "____");
    gen_one(2500, 2500, "a___");
    gen_one(2500, 2500, "_B__");
    gen_one(2500, 2500, "Ab__");
    gen_one(2500, 2500, "___v");
    gen_one(2500, 2500, "A__V");
    gen_one(2500, 2500, "aB_V");

    sid = 2, pid = 0;
    gen_one(250000, 250000, "__q_");
    gen_one(250000, 250000, "A_q_");
    gen_one(250000, 250000, "_bq_");
    gen_one(250000, 250000, "aBq_");
    gen_one(250000, 250000, "__qV");
    gen_one(250000, 250000, "AbqV");

    sid = 3, pid = 0;
    gen_one(100, 250000, "____");
    gen_one(100, 250000, "ab__");
    gen_one(100, 250000, "A__V");
    gen_one(100, 250000, "a__v");
    gen_one(100, 250000, "_B_v");
    gen_one(100, 250000, "_b_V");

    sid = 4, pid = 0;
    gen_one(250000, 250000, "____");
    gen_one(250000, 250000, "A___");
    gen_one(250000, 250000, "_b__");
    gen_one(250000, 250000, "aB__");
    gen_one(250000, 250000, "___V");
    gen_one(250000, 250000, "Ab_V");

    sid = 0, pid = 2;
    gen_one(250000, 250000, "__q_");
    gen_one(100, 250000, "____");
    return 0;
}