#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2000 + 5;
const int P = 998244353;

int N, M;
char a[MAX_N][MAX_N];
int b[MAX_N][MAX_N];
int ans;
struct Tuple {
    int x, y, z;
    Tuple() : x(0), y(0), z(0) {}
    Tuple(int x_, int y_, int z_) : x(x_), y(y_), z(z_) {}
    Tuple inc() const {
        Tuple c;
        c.z = (z + 2ll * y + x) % P;
        c.y = y + x, c.y -= c.y >= P ? P : 0;
        c.x = x;
        return c;
    }
    void operator += (const Tuple &b) {
        x += b.x, x -= x >= P ? P : 0;
        y += b.y, y -= y >= P ? P : 0;
        z += b.z, z -= z >= P ? P : 0;
    }
} f[MAX_N][MAX_N];

int main() {
    assert(scanf("%d%d", &N, &M) == 2);
    assert(1 <= N && N <= 2000);
    assert(1 <= M && M <= 2000);
    for (int i = 1; i <= N; i ++) {
        assert(scanf("%s", a[i] + 1) == 1);
        assert(a[i][M + 1] == 0);
        for (int j = 1; j <= M; j ++) {
            assert('X' <= a[i][j] && a[i][j] <= 'Y');
            b[i][j] = b[i - 1][j] + b[i][j - 1];
            b[i][j] += i == 1 && j == 1;
            b[i][j] -= b[i][j] >= P ? P : 0;
            assert(0 <= b[i][j] && b[i][j] < P);
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            if (a[i][j] == 'Y') {
                int s = i == 1 && j == 1;
                if (a[i - 1][j] == 'X') s += b[i - 1][j];
                if (a[i][j - 1] == 'X') s += b[i][j - 1];
                s -= s >= P ? P : 0;
                f[i][j].x = s;
                if (a[i - 1][j] == 'Y') f[i][j] += f[i - 1][j].inc();
                if (a[i][j - 1] == 'Y') f[i][j] += f[i][j - 1].inc();
                int t = i == N && j == M;
                if (a[i + 1][j] == 'X') t += b[N - i][M - j + 1];
                if (a[i][j + 1] == 'X') t += b[N - i + 1][M - j];
                t -= t >= P ? P : 0;
                ans = (ans + 1ll * t * f[i][j].z) % P;
                printf("i=%d, j=%d, s=%d, f=%d,%d,%d, t=%d, ans=%d\n", i, j, s, f[i][j].x, f[i][j].y, f[i][j].z, t, ans);
            }
        }
    }
    printf("%d\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}