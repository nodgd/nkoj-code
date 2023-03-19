#include <bits/stdc++.h>

using namespace std;

typedef double f64;
const int MAX_N = 1000 + 5;
const f64 INF = 1e100;

int N;
struct Point {
    f64 x, y;
} a_[MAX_N], a[MAX_N << 1];
f64 d[MAX_N][MAX_N];
f64 f[MAX_N][MAX_N][2];
char fp[MAX_N][MAX_N][2];
int ans[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%lf%lf", &a_[i].x, &a_[i].y);
    }
    int k = 0;
    f64 t = -INF;
    for (int i = 1; i <= N; i ++) {
        if (t < a_[i].y) {
            t = a_[i].y, k = i;
        }
    }
    for (int i = 0; i < N; i ++) {
        a[N + i] = a_[k + i <= N ? k + i : k + i - N];
        a[N - i] = a_[k - i >= 1 ? k - i : k - i + N];
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            f64 dx = a[i].x - a[j].x;
            f64 dy = a[i].y - a[j].y;
            d[i][j] = sqrt(dx * dx + dy * dy);
        }
    }
    auto dis = [] (int i, int j) {
        i -= i <= N ? 0 : N;
        j -= j <= N ? 0 : N;
        if (i > j) swap(i, j);
        return d[i][j];
    };
    auto upd = [] (f64 &f, char &fp, f64 t, char k) {
        if (f > t) f = t, fp = k;
    };
    for (int i = 0; i < N; i ++) {
        for (int j = 0; i + j < N; j ++) {
            if (i == 0 && j == 0) continue;
            f[i][j][0] = f[i][j][1] = INF;
            if (i > 0) upd(f[i][j][0], fp[i][j][0], f[i - 1][j][0] + dis(N - i, N - i + 1), 0);
            if (i > 0) upd(f[i][j][0], fp[i][j][0], f[i - 1][j][1] + dis(N - i, N + j), 1);
            if (j > 0) upd(f[i][j][1], fp[i][j][1], f[i][j - 1][0] + dis(N + j, N - i), 0);
            if (j > 0) upd(f[i][j][1], fp[i][j][1], f[i][j - 1][1] + dis(N + j, N + j - 1), 1);
        }
    }
    int ii = -1, jj = -1, kk = 0;
    t = INF;
    for (int i = 0, j; i < N; i ++) {
        j = N - 1 - i;
        if (t > f[i][j][0]) {
            t = f[i][j][0], ii = i, jj = j, kk = 0;
        }
        if (t > f[i][j][1]) {
            t = f[i][j][1], ii = i, jj = j, kk = 1;
        }
    }
    for (ans[0] = N; ii || jj; ) {
        if (kk == 0) {
            ans[ii + jj] = N - ii;
            kk = fp[ii][jj][kk];
            ii --;
        } else {
            ans[ii + jj] = N + jj;
            kk = fp[ii][jj][kk];
            jj --;
        }
    }
    for (int i = 0; i < N; i ++) {
        int j = ans[i] - N + k;
        j += j >= 1 ? 0 : N;
        j -= j <= N ? 0 : N;
        printf("%d%c", j, i + 1 < N ? ' ' : '\n');
    }
    return 0;
}