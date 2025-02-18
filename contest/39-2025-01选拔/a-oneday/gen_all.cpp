#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(202501);
int pid;
char fn[1000];

int solve(int n, int x, int y, int u, int v) {
    y -= x, y += y < 0 ? n : 0;
    u -= x, u += u < 0 ? n : 0;
    v -= x, v += v < 0 ? n : 0;
    x = 0;
    if (y <= v && (u == 0 || u > v)) {
        return 1;
    } else if (y <= u && (u < v || v == 0)) {
        return 2;
    } else if (u > v && u <= y) {
        return 3;
    } else if (u < v && v <= y) {
        return 4;
    } else if (u <= y && y < v) {
        return 5;
    } else if (u > v) {
        return 6;
    }
    return -1;
}
int gen_one(array<int,4> &a) {
    sprintf(fn, "data/%02d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int n = 1e9;
    n = Rand() % (n / 10 * 9) + (n / 10);
    int b[4];
    for (int i = 0; i < 4; i += b[i] >= 0) {
        b[i] = Rand() % n;
        for (int j = 0; j < i; j ++) {
            if (b[i] == b[j]) b[i] = -1;
        }
    }
    sort(b, b + 4);
    int x = b[a[0]], y = b[a[1]];
    int u = b[a[2]], v = b[a[3]];
    fprintf(f, "%d %d %d %d %d\n", n, x, y, u, v);
    fclose(f);
    sprintf(fn, "my-1.exe < data/%02d.in > data/%02d.out", pid, pid);
    system(fn);
    return solve(n, x, y, u, v);
}

int main() {
    vector<array<int,4>> ds;
    for (int x = 0; x < 4; x ++) {
        for (int y = 0; y < 4; y ++) {
            if (x == y) continue;
            for (int u = 0; u < 4; u ++) {
                for (int v = 0; v < 4; v ++) {
                    if (u == v) continue;
                    int c[4] = {};
                    c[x] ++, c[y] ++;
                    c[u] ++, c[v] ++;
                    int ok = 1;
                    if (!c[0] && c[1]) ok = 0;
                    if (!c[1] && c[2]) ok = 0;
                    if (!c[2] && c[3]) ok = 0;
                    if (ok) {
                        ds.push_back({x, y, u, v});
                    }
                }
            }
        }
    }
    printf("ds.size=%d\n", (int)ds.size());

    int n = ds.size();
    vector<int> ans(n, 0);
    for (int i = 0; i < n; i ++) {
        ans[i] = gen_one(ds[i]);
        assert(1 <= ans[i] && ans[i] <= 6);
    }

    pid = 1001;
    for (int k = 1, i; k <= 6; k ++) {
        printf("[%d]\n", k);
        for (int i = 0; i < n; i ++) {
            if (ans[i] == k) {
                printf("%d(%d,%d,%d,%d)\n", i, ds[i][0], ds[i][1], ds[i][2], ds[i][3]);
            }
        }
        printf("\n");

        do {
            i = Rand() % n + 1;
        } while (ans[i] != k);
        gen_one(ds[i]);
    }
    return 0;
}