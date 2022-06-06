#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x9420A);

const int T = 100000;
const int MAX_T = T + 5;
const int MAX_N = 70 + 5;
const int SUM_N = 2e6;

namespace GEN_TREE {
    struct Edge {
        int x, y;
    };
    struct Tree {
        int n;
        Edge e[MAX_N];
        void star() {
            for (int i = 1; i < n; i ++) {
                e[i].x = i + 1;
                e[i].y = 1;
            }
        }
        void line() {
            for (int i = 1; i < n; i ++) {
                e[i].x = i + 1;
                e[i].y = i;
            }
        }
        void binary() {
            for (int i = 1; i < n; i ++) {
                e[i].x = i + 1;
                e[i].y = e[i].x >> 1;
            }
        }
        void star_line() {
            for (int i = 1; i < n; i ++) {
                e[i].x = i + 1;
                e[i].y = Rand() & 7 ? i : 1;
            }
        }
        void random() {
            for (int i = 1; i < n; i ++) {
                e[i].x = i + 1;
                e[i].y = Rand() % i + 1;
            }
        }
        void shuffle() {
            static int p[MAX_N];
            for (int i = 1; i <= n; i ++) {
                p[i] = i;
            }
            ::shuffle(p + 1, p + 1 + n, Rand);
            for (int i = 1; i < n; i ++) {
                e[i].x = p[e[i].x];
                e[i].y = p[e[i].y];
                if (Rand() & 1) {
                    swap(e[i].x, e[i].y);
                }
            }
            ::shuffle(e + 1, e + n, Rand);
        }
        void print() {
            printf("%d\n", n);
            for (int i = 1; i < n; i ++) {
                printf("%d %d\n", e[i].x, e[i].y);
            }
        }
    } tr[MAX_T];

    int vis[MAX_N];
    void main() {
        for (int i = 1; i <= SUM_N; i ++) {
            int j = i;
            while (j > T || tr[j].n == 70) {
                j = Rand() * Rand() % T + 1;
            }// 故意不均匀
            tr[j].n ++;
        }
        for (int i = 1; i <= T; i ++) {
            int n = tr[i].n;
            vis[n] ++;
            if (vis[n] <= 2) {
                tr[i].star();
            } else if (vis[n] <= 4) {
                tr[i].line();
            } else if (vis[n] <= 6) {
                tr[i].binary();
            } else if (vis[n] <= 8) {
                tr[i].star_line();
            } else {
                tr[i].random();
            }
            if (Rand() & 3) {
                tr[i].shuffle();
            }
        }
    }
}

int main() {
    GEN_TREE::main();
    printf("encode %d\n", T);
    for (int i = 1; i <= T; i ++) {
        GEN_TREE::tr[i].print();
    }
    return 0;
}