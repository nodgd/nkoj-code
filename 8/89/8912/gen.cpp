#include <bits/stdc++.h>

using namespace std;

struct Point {
    int x, y;
    bool operator < (const Point &b) const {
        return x < b.x || x == b.x && y < b.y;
    }
} p[3000 + 5];

int main() {
    mt19937 Rand;
    {
        int x = 0;
        FILE *f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
        Rand.seed(x);
    }

    system("g++ gen_validator.cpp -o gen_validator.exe -O2");

    while (1) {
        FILE *f = fopen("datax.in", "w");
        int N = 3000;
        int X = 100000;
        int R = X - Rand() % 1000;
        fprintf(f, "%d %d\n", N, R);
        set<Point> s;
        for (int i = 1; i <= N; i ++) {
            while (1) {
                p[i].x = Rand() % (X * 2 + 1) - X;
                p[i].y = Rand() % (X * 2 + 1) - X;
                if (Rand() % 3 == 0) p[i].y = 0;
                if (s.count(p[i])) continue;
                if (1ll * p[i].x * p[i].x + 1ll * p[i].y * p[i].y >= 1ll * R * R) continue;
                bool ok = 1;
                for (int j = 1; j < i && ok; j ++) {
                    long long dx = p[i].x - p[j].x, dy = p[i].y - p[j].y;
                    if (dx * dx + dy * dy == 1ll * R * R) ok = 0;
                }
                if (ok) break;
            }
            s.insert(p[i]);
            fprintf(f, "%d %d\n", p[i].x, p[i].y);
        }
        fclose(f);

        system("gen_validator.exe < datax.in > gen_validator.out");
        f = fopen("gen_validator.out", "r");
        int a1 = 0, a2 = 0, a3 = 0;
        fscanf(f, "%d%d%d", &a1, &a2, &a3);
        fclose(f);
        int va = a1 == a2 && a1 == a3 && a1 > 0;
        fprintf(stderr, va ? "g\n" : "b");
        if (va == 1) break;
    }
    return 0;
}