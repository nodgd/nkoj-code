#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 3000 + 5;

int N, M, Ty;
char a[MAX_N][MAX_N];

void gen_random_shuffle() {
    for (int i = 1; i <= N + M; i ++) {
        if (rand() & 1) {
            int x1 = rand() % N + 1;
            int x2 = rand() % N + 1;
            for (int y = 1; y <= M; y ++) {
                swap(a[x1][y], a[x2][y]);
            }
        } else {
            int y1 = rand() % M + 1;
            int y2 = rand() % M + 1;
            for (int x = 1; x <= N; x ++) {
                swap(a[x][y1], a[x][y2]);
            }
        }
    }
}
void gen_full(char c) {
    assert(c == '.' || c == '#');
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            a[i][j] = c;
        }
    }
}
void gen_almost(int n, char c) {
    assert(c == '.' || c == '#');
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            a[i][j] = c;
        }
    }
    c ^= '.' ^ '#';
    for (int i = 1; i <= n; i ++) {
        int x = rand() % N + 1;
        int y = rand() % M + 1;
        a[x][y] = c;
    }
}
void gen_divide_3() {
    static int row[MAX_N], col[MAX_N];
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            a[i][j] = '.';
        }
    }
    for (int i = 1; i <= N; i ++) {
        row[i] = rand() % 3;
    }
    for (int i = 1; i <= M; i ++) {
        col[i] = rand() % 3;
    }
    int n = max(N, M);
    n *= log(n) * log(n);
    for (int i = 1; i <= n; i ++) {
        int x = rand() % N + 1;
        int y = rand() % M + 1;
        if (a[x][y] == '.' && row[x] && col[y]) {
            a[x][y] = '#';
            row[x] -= row[x] == 1;
            col[y] -= col[y] == 1;
        }
    }
}
void gen_smallest_1() {
    assert(N == M);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            a[i][j] = '.';
        }
        a[i][i] = '#';
        if (i << 1 <= N) a[i][M + 1 - i] = '#';
    }
}
void gen_smallest_2() {
    assert(N == M);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            a[i][j] = '.';
        }
        a[i][i] = '#';
        if (i < N && (i & 1)) a[i][i + 1] = '#';
    }
}
void gen_diag() {
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            a[i][j] = '.';
        }
        if (i <= N && i <= M) a[i][i] = '#';
    }
}
void gen_diag_block() {
    static int x[MAX_N], y[MAX_N], vis[MAX_N];
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            a[i][j] = '.';
        }
    }
    int n = min(N, M) / 3;
    for (int i = 1; i <= n; i ++) {
        do x[i] = rand() % (N - 1) + 1;
        while (vis[x[i]] & 1);
        vis[x[i]] |= 1;
        do y[i] = rand() % (M - 1) + 1;
        while (vis[y[i]] & 2);
        vis[y[i]] |= 2;
    }
    sort(x + 1, x + 1 + n);
    sort(y + 1, y + 1 + n);
    x[++ n] = N, y[n] = M;
    for (int i = 1; i <= n; i ++) {
        int xl = x[i - 1] + 1, xr = x[i];
        int yl = y[i - 1] + 1, yr = y[i];
        for (int x = xl; x <= xr; x ++) {
            for (int y = yl; y <= yr; y ++) {
                a[x][y] = '#';
            }
        }
    }
}
void gen_few(int n) {
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            a[i][j] = '.';
        }
    }
    n = min(n, N * M);
    for (int i = 1; i <= n; i ++) {
        int x, y;
        do {
            x = rand() % N + 1;
            y = rand() % M + 1;
        } while (a[x][y] == '#');
        a[x][y] = '#';
    }
}

int main(int argc, char* argv[]) {
    assert(argc == 4);
    N = atoi(argv[1]);
    M = atoi(argv[2]);
    Ty = atoi(argv[3]);
    srand((Ty << 24 | N << 12 | M) % 10007);
    for (int i = 1; i < 1e9; i += rand());

    if (Ty == 1) {
        gen_full('.');
    } else if (Ty == 2) {
        gen_full('#');
    } else if (11 <= Ty && Ty <= 20) {
        gen_almost(1 << Ty - 11, '.');
    } else if (21 <= Ty && Ty <= 30) {
        gen_almost(1 << Ty - 21, '#');
    } else if (Ty == 101) {
        gen_divide_3();
    } else if (Ty == 102) {
        gen_smallest_1();
    } else if (Ty == 103) {
        gen_smallest_2();
    } else if (Ty == 104) {
        gen_diag();
    } else if (105 <= Ty && Ty <= 106) {
        gen_diag_block();
    } else if (Ty == 202) {
        gen_smallest_1(), gen_random_shuffle();
    } else if (Ty == 203) {
        gen_smallest_2(), gen_random_shuffle();
    } else if (Ty == 204) {
        gen_diag(), gen_random_shuffle();
    } else if (205 <= Ty && Ty <= 206) {
        gen_diag_block(), gen_random_shuffle();
    } else if (301 <= Ty) {
        gen_few(Ty - 300);
    }

    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        printf("%s\n", a[i] + 1);
    }
    return 0;
}