#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int a[MAX_N];

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    int T = 6;
    int N = 100000;
    int M = N - rand() - 1;
    string fn = "data" + to_string(T) + ".in";
    FILE* f = fopen(fn.c_str(), "w");
    for (int i = 1; i <= N; i ++) {
        int j = rand() % i + 1;
        a[i] = a[j];
        a[j] = i;
    }
    set<pair<int, int>> e;
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        int x, y;
        if (i <= M / 3) {
            x = i + 1;
            y = i;
        } else {
            do {
                x = (rand() << 15 ^ rand()) % (N - 1) + 2;
                y = x - 1 - rand() % 10;
                if (rand() & 1) {
                    y = (rand() << 15 ^ rand()) % (M / 3) + 1;
                }
            } while (y < 0 || e.count(make_pair(x, 0)));
        }
        e.insert(make_pair(x, 0));
        fprintf(f, "%d %d\n", a[x], a[y]);
    }
    fclose(f);
    fn = "my-1.exe < data" + to_string(T) + ".in > data" + to_string(T) + ".ans";
    system(fn.c_str());
    return 0;
}