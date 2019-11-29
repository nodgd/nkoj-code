#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int a[MAX_N];

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    int T = 0;
    int N = 1000;
    int M = 3000;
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
        // if (i <= N / 2) {
        //     x = i + 1;
        //     y = i;
        // } else {
            do {
                x = (rand() << 15 ^ rand()) % N + 1;
                if (x <= N / 2) {
                    y = x - rand() % 2 - 1;
                } else {
                    y = x - rand() % 20 - 1;
                }
            } while (y < 1 || e.count(make_pair(x, y)));
        // }
        e.insert(make_pair(x, y));
        // fprintf(f, "%d %d\n", a[x], a[y]);
        fprintf(f, "%d %d\n", x, y);
    }
    fclose(f);
    fn = "my-1.exe < data" + to_string(T) + ".in > data" + to_string(T) + ".ans";
    system(fn.c_str());
    return 0;
}