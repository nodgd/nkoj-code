#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(11100);
int pid;
char fn[1000];

typedef __uint128_t u128;
const int MAX_N = 30 + 5;
const int MAX_M = 30 * 30 + 5;

u128 g[MAX_N][MAX_M];

string to_string(u128 x) {
    string s = "";
    if (x == 0) return "0";
    for (; x; x /= 10) s += '0' + x % 10;
    reverse(s.begin(), s.end());
    return s;
}

void init_dp(int N) {
    static u128 f[MAX_N][MAX_N][MAX_M];
    memset(f, 0, sizeof(f));
    f[1][0][0] = 1;
    f[1][1][2] = 1;
    for (int i = 1; i < N; i ++) {
        for (int j = 0; j <= i && j <= N - i; j ++) {
            for (int k = 0; k <= N * N; k ++) {
                u128 fijk = f[i][j][k];
                if (!fijk) continue;
                if (j - 1 <= N - i + 1) {
                    f[i + 1][j - 1][k + (j - 1) * 2] += fijk * j * j;
                }
                if (j + 0 <= N - i + 1) {
                    f[i + 1][j + 0][k + (j + 0) * 2] += fijk * (j * 2 + 1);
                }
                if (j + 1 <= N - i + 1) {
                    f[i + 1][j + 1][k + (j + 1) * 2] += fijk;
                }
            }
        }
    }
    for (int k = 0; k <= N * N; k ++) {
        g[N][k] = f[N][0][k];
    }
}

set<pair<int,int>> ds;
void gen_one(int T, int N_, u128 K_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    // if (T == 100) T = 25;
    fprintf(f, "%d\n", T);
    int K1 = 0;
    for (int tid = 1; tid <= T; tid ++) {
        int N, M;
        do {
            N = 0, M = 0;
            for (int i = 1; i <= min(pid * 2, 8); i ++) {
                N = max(N, (int)(Rand() % N_ + 1));
            }
            for (int i = 1; i <= 3; i ++) {
                int M_;
                do {
                    M_ = Rand() % (N * N);
                } while (g[N][M_] == 0);
                if (g[N][M] < g[N][M_]) M = M_;
            }
        } while (ds.count(make_pair(N, M)) || pid > 1 && K1 > 3);
        ds.insert(make_pair(N, M));
        u128 K = ((u128)Rand() << 63 ^ Rand()) % g[N][M] + 1;
        assert(1 <= K && K <= g[N][M]);
        if (K == 1) K1 ++;
        fprintf(f, "%d %d %s\n", N, M, to_string(K).c_str());
    }
    fclose(f);
    sprintf(fn, "tle.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    for (int n = 1; n <= 30; n ++) {
        init_dp(n);
    }

    gen_one(100, 10, -1);
    gen_one(100, 20, -1);
    gen_one(100, 30, 1000);
    gen_one(5, 30, -1);
    gen_one(100, 30, -1);
    return 0;
}