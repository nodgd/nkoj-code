#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;
const int MAX_M = 500000 + 5;

int id[MAX_N];
struct Edge {
    int x, y, z;
} e[MAX_M];
int l0[15];

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand() & 0xffff);
    int T = 20;
    freopen(("odd/odd" + to_string(T) + ".in").c_str(), "w", stdout);
    int N = T == 1 ? 8 :
            T == 2 ? 12 :
            T == 3 ? 18 :
            T == 4 ? 100 :
            T == 5 ? 500 :
            T == 6 ? 2000 : 
            T <= 10 ? 50000 : 
            200000;
    int M = T == 1 ? 24 : 
            T == 2 ? 60 :
            T == 3 ? 100 : 
            T == 4 ? 500 :
            T == 5 ? 2000 :
            T == 6 ? 5000 :
            T <= 10 ? 200000 :
            T <= 12 ? N - 1 :
            T <= 14 ? N :
            500000;

    int L = 1000000000;
    int Ln = T == 7 || T == 15 ? 1 : 10;
    for (int i = 1; i <= Ln; i ++) {
        l0[i] = rand() % (L + 1);
    }
    for (int i = 1; i <= N; i ++) {
        int j = rand() % i + 1;
        id[i] = id[j]; id[j] = i;
    }
    for (int i = 1; i <= N; i ++) {
        int j = rand() % i + 1;
        swap(id[i], id[j]);
    }
    double ik = 1.0 * M / N;
    int cnt = 0, el, er = 0;
    for (int r = 0; r < N;) {
        int l = r + 1;
        r = l + rand() % (l <= N / 3 * 2 ? N / 3 : N / 100);
        if (T <= 4 || M <= N) r = N;
        if (T < 20) r += r & 1;
        r = min(r, N);
        el = er + 1;
        er = r * ik + 0.5;
        if (++ cnt < 20) {
            fprintf(stderr, "l=%d, r=%d, el=%d, er=%d\n", l, r, el, er);
        }
        for (int i = el; i <= er; i ++) {
            int x, y, z;
            if (i <= el + r - l - 1) {
                x = rand() % (i - el + 1) + l;
                y = i - el + l + 1;
                z = rand() % (L / 10 * 3 + 1);
            } else {
                do {
                    x = l + rand() % (r - l + 1);
                    y = l + rand() % (r - l + 1);
                } while (x == y);
                z = rand() % (L / 10 * 9 + 1) + L / 10;
            }
            // z = rand() % (L + 1);
            if (T == 7 || T == 8 || T == 15 || T == 16) {
                z = l0[rand() % Ln + 1];
            }

            e[i] = (Edge) {id[x], id[y], z};
        }
    }
    fprintf(stderr, "cnt=%d, er=%d\n", cnt, er);

    for (int k = 1; k <= 20; k ++) {
        for (int i = 1; i <= M; i ++) {
            int j = rand() % M + 1;
            swap(e[i], e[j]);
            if (rand() % 10007 & 1) {
                swap(e[i].x, e[i].y);
            }
        }
    }

    printf("%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        assert(e[i].x && e[i].y && e[i].x != e[i].y);
        printf("%d %d %d\n", e[i].x, e[i].y, e[i].z);
    }
    return 0;
}