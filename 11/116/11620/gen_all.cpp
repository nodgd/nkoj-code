#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11620);
int pid;
char fn[1000];

const int MAX_N = 200000 + 5;

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    printf("pid=%d\n", pid);

    int T = 0;
    static vector<int> a[MAX_N];
    auto vrand = [&] (vector<int> &b) -> void {
        static int v[MAX_N], vis[MAX_N], vis_;
        vis_ ++;
        int n = b.size();
        for (int i = 1; i <= n; i ++) {
            do {
                v[i] = Rand() % n + 1;
            } while (vis[v[i]] == vis_);
            vis[v[i]] = vis_;
        }
        for (int i = 0; i < n; i ++) {
            assert(0 < b[i] && b[i] <= n);
            b[i] = v[b[i]];
        }
    };

    if (pid == 1) {
        static int n, sn, b[100];
        auto dfs_push = [&] () {
            sn += n, T ++;
            a[T] = vector<int>(b, b + n);
            vrand(a[T]);
        };
        function<void(int,int)> dfs = [&] (int i, int m) -> void {
            if (sn + n > N) return;
            if (i == n) return dfs_push();
            for (b[i] = 1; b[i] <= m; b[i] ++) {
                dfs(i + 1, m + (b[i] == m));
                if (sn + n > N) return;
            }
        };
        T = 0, sn = 0;
        for (n = 1; ; n ++) {
            dfs(0, 1);
            if (sn + n > N) break;
        }
        printf("T=%d, sn=%d\n", T, sn);
        shuffle(a + 1, a + 1 + T, Rand);
    } else if (pid == 2) {
        a[T = 1].resize(N);
        for (int i = 0; i < N; i ++) {
            if (i == 0 || Rand() % 100 == 0) {
                a[1][i] = Rand() % 3 + 1;
            } else {
                a[1][i] = a[1][i - 1];
            }
        }
        vrand(a[1]);
    } else if (pid == 3) {
        static int b[MAX_N << 1];
        b[0] = 2, b[1] = 3;
        int n;
        for (n = 2; n < N; n <<= 1) {
            for (int i = 0; i < n; i ++) {
                b[i + n] = b[i] ^ 1;
            }
        }
        int k = Rand() % (n - N);
        a[T = 1] = vector<int>(b + k, b + k + N);
        vrand(a[1]);
    } else if (pid == 4) {
        string A = "ab", B = "a", C;
        while (A.size() < N) {
            C = A + B, B = A, A = C;
        }
        a[T = 1].resize(N);
        for (int i = 0; i < N; i ++) {
            a[1][i] = A[i] - 'a' + 1;
        }
        vrand(a[1]);
    } else if (pid == 5) {
        a[T = 1].resize(N);
        for (int i = 0, j = 0; i < N; i ++, j ++) {
            if (Rand() % 100 == 0) j = 0;
            if (j == i) {
                a[1][i] = Rand() % N + 1;
            } else {
                a[1][i] = a[1][j];
            }
        }
    }

    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int n = a[tid].size();
        fprintf(f, "%d\n", n);
        for (int i = 0; i < n; i ++) {
            fprintf(f, "%d%c", a[tid][i], i + 1 < n ? ' ' : '\n');
        }
        a[tid].clear();
    }

    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(2e5);
    gen_one(2e5);
    gen_one(2e5);
    gen_one(2e5);
    gen_one(2e5);
    return 0;
}