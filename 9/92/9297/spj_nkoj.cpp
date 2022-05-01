#include <cstdio>
#include <cstdlib>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
void judge_exit(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

typedef long long i64;
const int MAX_N = 500 + 5;

int N, K, n;
i64 a[MAX_N], b[MAX_N];
__int128_t c[MAX_N * MAX_N];

inline i64 gcd(i64 x, i64 y) {
    for (i64 t; y; t = x, x = y, y = t % x);
    return x;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) judge_exit(0, "file error");

    fscanf(fin, "%d", &K);
    fclose(fin);

    if (fscanf(fout, "%d", &N) != 1 || N < 1 || N > 500) {
        judge_exit(0, "N error");
    }
    for (int i = 1, x; i <= N; i ++) {
        if (fscanf(fout, "%d", &x) != 1 || x < 0 || x > 2333333) {
            judge_exit(0, "a[i] error");
        }
        a[i] = a[i - 1] + x;
        b[i] = b[i - 1] + 1ll * x * x;
    }
    for (int i = 0; i < N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            i64 u = j - i, v = a[j] - a[i], w = b[j] - b[i];
            i64 s = w * u - v * v;
            i64 t = gcd(u * u, s);
            // printf("i=%d,j=%d,s=%lld,u=%lld\n", i, j, s, u);
            s /= t, u = u * u / t;
            c[++ n] = (__int128_t)s << 20 | u;
        }
    }
    sort(c + 1, c + 1 + n);
    n = unique(c + 1, c + 1 + n) - c - 1;
    if (n != K) judge_exit(0, "wrong answer");
    judge_exit(1, "ok");
    return 0;
}