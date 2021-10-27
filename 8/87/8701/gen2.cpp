#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;

int N;
int a[MAX_N][MAX_N], b[MAX_N][MAX_N];
int Pid, vr[MAX_N], vc[MAX_N][MAX_N];

void gen_write() {
    //verify
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            vc[i][j] = 0;
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            vr[j] = 0;
        }
        for (int j = 1; j <= N; j ++) {
            assert(!vr[a[i][j]]);
            vr[a[i][j]] = 1;
            assert(!vc[j][a[i][j]]);
            vc[j][a[i][j]] = 1;
        }
    }

    //write
    static char fn[100];
    sprintf(fn, "%d.in", ++ Pid);
    FILE *f = fopen(fn, "wb");
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            fprintf(f, "%d%c", a[i][j], j < N ? ' ' : '\n');
        }
    }
    fprintf(f, "\n");
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            if (Pid == 20) b[i][j] = N + 1 - a[i][j];
            fprintf(f, "%d%c", b[i][j], j < N ? ' ' : '\n');
        }
    }
    fclose(f);
}

char e[MAX_N][MAX_N];
int p[MAX_N], q[MAX_N], lnk[MAX_N], vis[MAX_N], vis_;

int dfs_hungary(int i) {
    for (int jj = 1; jj <= N; jj ++) {
        int j = q[jj];
        if (vis[j] != vis_ && e[i][j]) {
            vis[j] = vis_;
            if (!lnk[j] || dfs_hungary(lnk[j])) {
                lnk[j] = i;
                return 1;
            }
        }
    }
    return 0;
}
void gen_latin(int n = -1) {
    if (n == -1) n = N;
    for (int i = 1; i <= N; i ++) {
        p[i] = q[i] = i;
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            e[i][j] = 1;
        }
    }
    for (int i = N; i > n; i --) {
        for (int j = 1; j <= N; j ++) {
            e[j][a[i][j]] = 0;
        }
    }
    // printf("gen_latin: N=%d\n", N);
    for (int x = n; x >= 1; x --) {
        random_shuffle(p + 1, p + 1 + N);
        random_shuffle(q + 1, q + 1 + N);
        for (int i = 1; i <= N; i ++) {
            vis[i] = lnk[i] = 0;
        }
        vis_ = 0;
        for (int ii = 1; ii <= N; ii ++) {
            vis_ ++;
            int i = p[ii];
            int t = dfs_hungary(i);
            if (t == 0) {
                fprintf(stderr, "N=%d, ii=%d, t=0, exit\n", N, ii);
                exit(0);
            }
        }
        for (int i = 1; i <= N; i ++) {
            a[x][lnk[i]] = i;
            e[lnk[i]][i] = 0;
        }
        // printf("    ");
        // for (int i = 1; i <= N; i ++) {
        //     printf("%d%c", a[x][i], i < N ? ' ' : '\n');
        // }
    }
}
void gen_normal(int N_) {
    N = N_;
    gen_latin();
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            b[i][j] = a[i][j];
        }
    }
    if (N > 2) gen_latin();
    gen_write();
}
void gen_case_a(int N_) {
    N = N_;
    gen_latin();
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            b[i][j] = a[i][j];
        }
    }
    gen_latin(2);
    gen_write();
}
void gen_case_b(int N_) {
    N = N_;
    for (int i = 1; i <= N; i ++) p[i] = i;
    random_shuffle(p + 1, p + 1 + N);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            a[i][j] = (p[i] + j - 2) % N + 1;
        }
    }
    random_shuffle(p + 1, p + 1 + N);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            b[i][j] = (p[i] + j - 2) % N + 1;
        }
    }
    gen_write();
}

int main() {
    srand(20211012);
    for (int i = 1; i < 1e9; i += rand());

    gen_normal(2);
    gen_normal(3);
    gen_normal(3);
    gen_normal(5);
    gen_normal(5);
    gen_normal(5);
    gen_normal(10);
    gen_normal(10);
    gen_normal(10);
    gen_normal(10);

    gen_normal(34);
    gen_normal(35);
    gen_case_a(99);
    gen_case_a(100);
    gen_case_b(99);
    gen_case_b(100);
    gen_normal(99);
    gen_normal(100);
    gen_normal(99);
    gen_normal(100);
    return 0;
}