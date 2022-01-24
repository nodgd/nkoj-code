#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;

int R, C, N, Q;
pair<int,int> p[MAX_N];

int main() {
    mt19937 Rand(time(0));
    N = 10;
    Q = 5;
    do {
        R = Rand() % N + 1;
        C = Rand() % N + 1;
    } while (1ll * R * C > N || 1ll * R * C == 1);
    N = R * C;
    for (int r = 0; r < R; r ++) {
        for (int c = 0; c < C; c ++) {
            p[r * C + c] = make_pair(r, c);
        }
    }
    shuffle(p, p + N, Rand);
    freopen("datax.in", "w", stdout);
    printf("%d %d %d\n", R, C, Q);
    for (int i = 0; i < N; i ++) {
        printf("%d %d\n", p[i].first, p[i].second);
    }
    for (int i = 0; i < Q; i ++) {
        int x, y;
        do {
            x = Rand() % N;
            y = Rand() % N;
        } while (x == y);
        printf("%d %d\n", x, y);
    }
    return 0;
}