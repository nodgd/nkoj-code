#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int a[MAX_N];

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    int T = 10;
    int N = 100000;
    int M = 300000;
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
        if (i <= N / 2) {
            x = i + 1;
            y = i;
        } else {
            do {
                if (rand() & 1) {
                    x = (rand() << 15 ^ rand()) % N + 1;
                    x = ((x - 1) / 10 + 1) * 10;
                    y = x - 1 - rand() % 10;
                } else {
                    x = (rand() << 15 ^ rand()) % (N / 2 + 1000) + 1 + N / 2 - 1000;
                    y = (rand() << 15 ^ rand()) % (N / 2 + 1000) + 1 + N / 2 - 1000;
                }
            } while (y < 1 || y > N || x < 1 || x > N || y >= x || e.count(make_pair(x, y)));
        }
        e.insert(make_pair(x, y));
        fprintf(f, "%d %d\n", a[x], a[y]);
    }
    fclose(f);
    fn = "my-1.exe < data" + to_string(T) + ".in > data" + to_string(T) + ".ans";
    system(fn.c_str());
    return 0;
}