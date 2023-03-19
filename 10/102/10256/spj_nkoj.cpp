#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    exit(0);
}

typedef double f64;
const int MAX_N = 1000 + 5;
const f64 INF = 1e100;

int N;
struct Point {
    f64 x, y;
} a_[MAX_N], a[MAX_N << 1];
f64 d[MAX_N][MAX_N];
f64 f[MAX_N][MAX_N][2];
int id[MAX_N], vis[MAX_N];

f64 solve() {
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
            f64 dx = a[i].x - a[j].x, dy = a[i].y - a[j].y;
            d[i][j] = sqrt(dx * dx + dy * dy);
        }
    }
    auto dis = [] (int i, int j) {
        i -= i <= N ? 0 : N;
        j -= j <= N ? 0 : N;
        if (i > j) i = i ^ j, j = i ^ j, i = i ^ j;
        return d[i][j];
    };
    auto upd = [] (f64 &f, f64 t) {
        if (f > t) f = t;
    };
    for (int i = 0; i < N; i ++) {
        for (int j = 0; i + j < N; j ++) {
            if (i == 0 && j == 0) continue;
            f[i][j][0] = f[i][j][1] = INF;
            if (i > 0) upd(f[i][j][0], f[i - 1][j][0] + dis(N - i, N - i + 1));
            if (i > 0) upd(f[i][j][0], f[i - 1][j][1] + dis(N - i, N + j));
            if (j > 0) upd(f[i][j][1], f[i][j - 1][0] + dis(N + j, N - i));
            if (j > 0) upd(f[i][j][1], f[i][j - 1][1] + dis(N + j, N + j - 1));
        }
    }
    t = INF;
    for (int i = 0, j; i < N; i ++) {
        j = N - 1 - i;
        if (t < f[i][j][0]) {
            t = f[i][j][0];
        }
        if (t < f[i][j][1]) {
            t = f[i][j][1];
        }
    }
    return t;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");

    fscanf(fin, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%lf%lf", &a_[i].x, &a_[i].y);
    }

    f64 res = 0;
    for (int i = 1; i <= N; i ++) {
        if (fscanf(fout, "%d", &id[i]) != 1) {
            quitf(0, "read id failed");
        }
        if (id[i] < 1 || id[i] > N || vis[id[i]]) {
            quitf(0, "not permutation");
        }
        vis[id[i]] = i;
        if (i > 1) {
            f64 dx = a_[id[i - 1]].x - a_[id[i]].x;
            f64 dy = a_[id[i - 1]].y - a_[id[i]].y;
            res += sqrt(dx * dx + dy * dy);
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }

    f64 ans = solve();
    f64 tmp = ans > res ? ans : res;
    if (abs(ans - res) > tmp > 1e-10) {
        quitf(0, "wrong answer, diff > 1e-10");
    }
    quitf(1, "ok");
    return 0;
}