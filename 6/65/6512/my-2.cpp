#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;
const int MAX_X = 10000 + 5;

int Ox = 5000, Oy = 5000, R = 10;
bool f[MAX_X][MAX_X];

int main() {
    int N;
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        int ox, oy, r;
        scanf("%d%d%d", &ox, &oy, &r);
        ox = ox * R + Ox;
        oy = oy * R + Oy;
        r *= R;
        printf("%d %d %d\n", ox, oy, r);
        for (int dx = -r; dx <= r; dx ++) {
            for (int dy = -r; dy <= r; dy ++) {
                if (dx * dx + dy * dy <= r * r + 0.1) {
                    f[ox + dx][oy + dy] = 1;
                }
            }
        }
    }
    int ans = 0;
    for (int x = 0; x < MAX_X; x ++) {
        for (int y = 0; y < MAX_X; y ++) {
            ans += f[x][y];
        }
    }
    printf("%lf\n", 1.0 * ans / (R * R));
    return 0;
}