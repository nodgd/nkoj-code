#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x9612);

const int MAX_N = 2000 + 5;

int T, N, M;
struct Point {
    int x, y;
    bool operator < (const Point &t) const {
        return x < t.x || x == t.x && y < t.y;
    }
} p[MAX_N];

void gen_write() {
    printf("%d %d\n", N, M);
    shuffle(p + 1, p + 1 + N, Rand);
    for (int i = 1; i <= N; i ++) {
        assert(1 <= p[i].x && p[i].x <= M);
        assert(1 <= p[i].y && p[i].y <= M);
        printf("%d %d\n", p[i].x, p[i].y);
    }
}

void gen1() {
    N = 2000;
    M = 100000;
    int dx = Rand() % (M - 40) + 1;
    int dy = Rand() % (M - 40) + 1;
    fprintf(stderr, "dx=%d, dy=%d\n", dx, dy);
    set<Point> s;
    for (int i = 1; i <= N; i ++) {
        if (i <= 1600) {
            p[i].x = (i - 1) / 40 + dx;
            p[i].y = (i - 1) % 40 + dy;
        } else {
            do {
                p[i].x = Rand() % M + 1;
                p[i].y = Rand() % M + 1;
            } while (s.count(p[i]));
        }
        s.insert(p[i]);
    }
    gen_write();
}
void gen2() {
    const int dx[] = {-2, -1, -1, -1, 0, 0, 0, 0, 1, 1, 1, 2};
    const int dy[] = {0, -1, 0, 1, -2, -1, 1, 2, -1, 0, 1, 0};
    N = 2000;
    M = 100000;
    set<Point> s;
    for (int i = 1; i <= N; i ++) {
        if (i > 3 && i <= N * 0.8) {
            do {
                int j = Rand() % (i - 1) + 1;
                int k = Rand() % 12;
                p[i].x = p[j].x + dx[k];
                p[i].y = p[j].y + dy[k];
            } while (s.count(p[i]));
        } else {
            do {
                p[i].x = Rand() % M + 1;
                p[i].y = Rand() % M + 1;
            } while (s.count(p[i]));
        }
        s.insert(p[i]);
    }
    gen_write();
}

int main() {
    freopen("3.in", "w", stdout);
    T = 10;
    printf("%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        tid & 1 ? gen1() : gen2();
    }
    return 0;
}