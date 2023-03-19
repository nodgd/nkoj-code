#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2000 + 5;
const int P = 998244353;

int N, M;
char a[MAX_N][MAX_N];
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
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%s", a[i & 1] + 1);
        for (int j = 1; j <= M; j ++) {
            f[i & 1][j] = Tuple(0, 0, 0);
            if (i == 1 && j == 1) f[i & 1][j].x = 1;
            f[i & 1][j] += a[i & 1][j] == 'Y' && a[~i & 1][j] == 'Y' ? f[~i & 1][j].inc() : f[~i & 1][j];
            f[i & 1][j] += a[i & 1][j] == 'Y' && a[i & 1][j - 1] == 'Y' ? f[i & 1][j - 1].inc() : f[i & 1][j - 1];
        }
    }
    printf("%d\n", f[N & 1][M].z);
    return 0;
}