#include <bits/stdc++.h>

using namespace std;

mt19937 Rand((random_device())());

int main() {
    int N = 1e5;
    int M = 1e5;
    int Q = 1e5;
    int H = 1e9;

    printf("%d %d %d\n", N, M, Q);
    set<pair<int,int>> s;
    for (int i = 1; i <= M; i ++) {
        int h, p;
        while (1) {
            h = Rand() % H + 1;
            p = Rand() % (N - 1) + 1;
            if (s.count(make_pair(h, p))) continue;
            if (s.count(make_pair(h, p - 1))) continue;
            if (s.count(make_pair(h, p + 1))) continue;
            break;
        }
        s.insert(make_pair(h, p));
        printf("%d %d\n", h, p);
    }
    for (int i = 1; i <= Q; i ++) {
        int h, p;
        while (1) {
            h = Rand() % H + 1;
            p = Rand() % (N - 1) + 1;
            if (s.count(make_pair(h, p))) continue;
            if (s.count(make_pair(h, p - 1))) continue;
            if (s.count(make_pair(h, p + 1))) continue;
            break;
        }
        s.insert(make_pair(h, p));
        printf("A %d %d\n", h, p);
    }
    return 0;
}