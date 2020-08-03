#include <bits/stdc++.h>

using namespace std;

struct Edge {
    int x, y, z;
} e[1 << 20 | 5];

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    int N = 200000;
    int M = 1000000;
    set<pair<int,int>> s;
    for (int i = 1, k = 1; i <= M; i ++) {
        if (i < N) {
            e[i].x = i;
            e[i].y = i + 1;
            e[i].z = rand() % 3 + 1;
        } else {
            if (rand() % 20 == 0) {
                k ++;
            }
            int t = 0;
            do {
                if (++ t == 200) {
                    t = 0;
                    k ++;
                }
                e[i].x = k;
                e[i].y = k + 1 + rand() % 30;
            } while (e[i].x == e[i].y || s.count(make_pair(e[i].x, e[i].y)));
            e[i].z = 10000 - rand() % 1000;
        }
        s.insert(make_pair(e[i].x, e[i].y));
        s.insert(make_pair(e[i].y, e[i].x));
    }
    for (int i = 1; i <= M; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        swap(e[i], e[j]);
    }
    freopen("datax.in", "w", stdout);
    printf("%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        printf("%d %d %d\n", e[i].x, e[i].y, e[i].z);
    }
    return 0;
}