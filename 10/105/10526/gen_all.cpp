#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0xcf1830f);
int pid;
char fn[10000];

const int MAX_N = 1000000 + 5;

int a[MAX_N];

void gen_one_rand(int N, int M, int Ty, FILE *&f) {
    int A = 1e9;
    for (int i = 1; i <= M; i ++) {
        a[i] = Rand() % (A + 1);
    }
    if (Ty == 1) {
        sort(a + 1, a + 1 + M);
    } else if (Ty == 2) {
        for (int i = 1, l, r; i <= 20; i ++) {
            do {
                l = Rand() % M + 1;
                r = l + Rand() % max(1, M / 5);
            } while (r > M);
            sort(a + l, a + r + 1);
        }
    } else if (Ty == 3) {
        sort(a + 1, a + 1 + M, greater<int>());
    } else if (Ty == 4) {
        for (int i = 1, l, r; i <= 20; i ++) {
            do {
                l = Rand() % M + 1;
                r = l + Rand() % max(1, M / 5);
            } while (r > M);
            sort(a + l, a + r + 1, greater<int>());
        }
    }
    if (N > M * (M + 1ll) / 2) {
        N = M * (M + 1ll) / 2;
    }
    fprintf(f, "%d %d\n", N, M);
    set<pair<int,int>> ss;
    for (int i = 1; i <= N; i ++) {
        int l, r;
        do {
            l = Rand() % M + 1;
            r = Rand() % M + 1;
        } while (l > r || ss.count(make_pair(l, r)));
        ss.insert(make_pair(l, r));
        fprintf(f, "%d %d\n", l, r);
    }
    for (int i = 1; i <= M; i ++) {
        fprintf(f, "%d%c", a[i], i < M ? ' ' : '\n');
    }
}

void gen_small() {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int T = 1e5;
    fprintf(f, "%d\n", T);
    static int n[MAX_N], m[MAX_N];
    for (int i = 1; i <= T; i ++) {
        n[i] = m[i] = 1;
    }
    for (int i = T + 1; i <= 1e6; i ++) {
        int j = Rand() % T + 1;
        n[j] ++;
    }
    for (int i = T + 1; i <= 1e6; i ++) {
        int j = Rand() % T + 1;
        m[j] ++;
    }

    for (int tid = 1; tid <= T; tid ++) {
        int ty = Rand() % 10 + 1;
        gen_one_rand(n[tid], m[tid], ty, f);
    }

    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}
void gen_big() {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    fprintf(f, "1\n");
    int N = 1e6, M = 1e6;
    int A = 1e9;

    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % (A + 1);
    }
    for (int k = 1; k <= 5; k ++) {
        int L = (k - 1) * (M / 5) + 1;
        int R = k * (M / 5);
        if (k == 1) {
            sort(a + L, a + R + 1);
        } else if (k == 2) {
            sort(a + L, a + R + 1, greater<int>());
        } else if (k == 3) {
            for (int i = 1, l, r; i <= 20; i ++) {
                do {
                    l = Rand() % (R - L + 1) + L;
                    r = l + Rand() % max(1, (R - L + 1) / 5);
                } while (r > R);
                sort(a + l, a + r + 1);
            }
        } else if (k == 4) {
            for (int i = 1, l, r; i <= 20; i ++) {
                do {
                    l = Rand() % (R - L + 1) + 1;
                    r = l + Rand() % max(1, (R - L + 1) / 5);
                } while (r > R);
                sort(a + l, a + r + 1, greater<int>());
            }
        }
    }

    set<pair<int,int>> ss;
    for (int i = 1; i <= N; i ++) {
        int ty = Rand() % 6 + 1, l, r;
        int L = 1, R = N;
        if (ty <= 5) {
            L = (ty - 1) * (M / 5) + 1;
            R = ty * (M / 5);
        }
        do {
            l = Rand() % (R - L + 1) + L;
            r = Rand() % (R - L + 1) + L;
        } while (l > r || ss.count(make_pair(l, r)));
        ss.insert(make_pair(l, r));
        fprintf(f, "%d %d\n", l, r);
    }
    for (int i = 1; i <= M; i ++) {
        fprintf(f, "%d%c", a[i], i < M ? ' ' : '\n');
    }

    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}


int main() {
    gen_small();
    gen_big();
    return 0;
}