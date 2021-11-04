#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 250000 + 5;
const int MAX_M = 50000 + 5;


void gen(int cid, int N, int M, int P, char Ty = 0) {
    static int fath[MAX_N], deg[MAX_N];
    static pair<int,int> pl[MAX_M];
    mt19937 R;
    R.seed(cid * 12345);

    P -= R() % (P / 2);
    if (Ty == 'A' || cid % 2 || cid >= 22) {
        P &= ~1;
    }

    if (Ty == 'A') {
        for (int i = 2; i <= N; i ++) {
            fath[i] = 1;
        }
    } else if (Ty == 'B') {
        for (int i = 2; i <= N; i ++) {
            fath[i] = i - 1;
        }
    } else if (N <= 100) {
        for (int i = 2; i <= N; i ++) {
            fath[i] = R() % (i - 1) + 1;
        }
    } else if (Ty == 0) {
        int D = sqrt(N);
        D = min(max(D, 50), 300);
        for (int i = 2; i <= N; i ++) {
            if (i <= N * 0.25) {
                fath[i] = i >> 1;
            } else if (i <= N * 0.50) {
                fath[i] = i - 1;
            } else if (i <= N * 0.75) {
                if (i % D <= 1) {
                    fath[i] = i - 1;
                } else {
                    fath[i] = i - i % D + 1;
                }
            } else {
                fath[i] = R() % (i - 1) + 1;
            }
            fath[i] = max(min(fath[i], i - 1), 1);
        }
    }

    for (int i = 1; i <= N; i ++) {
        deg[i] = 0;
    }
    for (int i = 2; i <= N; i ++) {
        deg[i] ++;
        deg[fath[i]] ++;
    }

    if (Ty == 'A') {
        for (int i = 1; i <= M; i ++) {
            int a = 1;
            int b = R() % (N - 1) + 2;
            pl[i] = make_pair(a, b);
        }
    } else if (M <= 50 || M < N * 0.1 || Ty == 'B') {
        for (int i = 1; i <= M; i ++) {
            int a = R() % N + 1;
            for (; a == 1; a = R() % N + 1);
            int b = fath[a];
            if (R() & 1) swap(a, b);
            if (R() & 1) swap(a, b);
            pl[i] = make_pair(a, b);
        }
    } else {
        for (int i = 1; i <= M; i ++) {
            if (i > M * 0.5) {
                int j = i - 1;
                if (R() % 2333 == 0) {
                    int j = R() % (M / 2) + 1;
                }
                pl[i] = pl[j];
            } else {
                int a = R() % N + 1;
                for (; a == 1; a = R() % N + 1);
                int b = fath[a];
                if (R() & 1) swap(a, b);
                if (R() & 1) swap(a, b);
                pl[i] = make_pair(a, b);
                if (i > 1 && R() % 10 == 0) {
                    int j = R() % (i - 1) + 1;
                    pl[i] = pl[j];
                }
            }
        }
    }
    if (M) {
        shuffle(pl + 1, pl + 1 + M, R);
    }

    static char buf[100], fn[100];
    sprintf(fn, "%d", cid);
    if (cid < 0) {
        sprintf(fn, "run%d", -cid);
    }
    sprintf(buf, "data/%s.in", fn);
    FILE *f = fopen(buf, "w");
    fprintf(f, "%d %d %d\n", N, M, P);
    for (int i = 2; i <= N; i ++) {
        assert(1 <= fath[i] && fath[i] <= i - 1);
        fprintf(f, "%d%c", fath[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int a = pl[i].first, b = pl[i].second;
        assert(1 <= a && a <= N && 1 <= b && b <= N);
        assert(fath[a] == b || a == fath[b]);
        fprintf(f, "%d %d\n", pl[i].first, pl[i].second);
    }
    fclose(f);
    sprintf(buf, "my-1.exe < data/%s.in > data/%s.ans", fn, fn);
    int tim = clock();
    system(buf);
    tim = clock() - tim;

    sprintf(buf, "data/%s.ans", fn);
    f = fopen(buf, "r");
    int tm = 0, zc = 0;
    for (int i = 1; i <= M + N - 1; i ++) {
        int t, p;
        fscanf(f, "%d%d", &t, &p);
        tm = max(tm, t);
        zc += t == 0;
    }
    fclose(f);
    printf("cid=%2d    N=%6d    M=%6d    P=%10d        tim=%4d    tm=%6d    zc=%6d\n", cid, N, M, P, tim, tm, zc);
}

int main() {
    int cid = 0;

    //1-6
    gen(++ cid, 10, 0, 10);
    gen(++ cid, 10, 1, 10);
    gen(++ cid, 100, 1, 100);
    gen(++ cid, 100, 1, 100);
    gen(++ cid, 100, 50, 1e9);
    gen(++ cid, 100, 50, 1e9);

    //7-12
    gen(++ cid, 1500, 1, 1500);
    gen(++ cid, 1500, 1, 1e9);
    gen(++ cid, 1500, 500, 1500);
    gen(++ cid, 1500, 500, 1e9);
    gen(++ cid, 1500, 500, 1e9);
    gen(++ cid, 1500, 500, 1e9);

    //13-16
    gen(++ cid, 80000, 1, 1e9);
    gen(++ cid, 80000, 20000, 50);
    gen(++ cid, 80000, 20000 - 66, 1e9);
    gen(++ cid, 80000, 20000, 1e9);

    //17-22
    gen(++ cid, 250000, 1, 1e9, 'A');
    gen(++ cid, 250000, 50, 1e9, 'A');
    gen(++ cid, 250000, 50000, 1e9, 'A');
    gen(++ cid, 250000, 1, 1e9, 'B');
    gen(++ cid, 250000, 50, 1e9, 'B');
    gen(++ cid, 250000, 50000, 1e9, 'B');

    //23-25
    gen(++ cid, 250000, 49, 50);
    gen(++ cid, 250000, 50000 - 23, 1e9);
    gen(++ cid, 250000, 50000, 1e9);
    
    //sample 3-5
    gen(-3, 1500, 1, 1e9, 'A');
    gen(-4, 1500, 1, 1e7, 'B');
    gen(-5, 1500, 50, 50 - 5);

    return 0;
}