#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    for (int T = 1; T <= 5; T ++) {
        string fn = "data/data" + to_string(T - 1) + ".in";
        FILE *f = fopen(fn.c_str(), "w");

        int N = 100000 - rand() % 1000;
        int M = 200000 - rand() % 1000;
        fprintf(f, "%d %d\n", N, M);
        const int MAX_N = 100000 + 5;
        static int v[MAX_N], d[MAX_N];
        static vector<tuple<int,int,int>> e;
        for (int i = 1; i <= N; i ++) {
            int j = (rand() << 15 | rand()) % i + 1;
            v[i] = v[j];
            v[j] = i;
        }
        for (int i = 1; i <= N; i ++) {
            if (v[i] == 1) {
                swap(v[i], v[1]);
            }
        }
        for (int i = 2; i <= N; i ++) {
            d[i] = d[i - 1] + rand() % 1000;
            int j = i - 1 - rand() % 50;
            while (j < 1 || j > N || d[i] - d[j] >= 10000 || d[i] - d[j] == 0) {
                j = i - 1 - rand() % 50;
            }
            int z = d[i] - d[j] + rand() % (10000 - d[i] + d[j] + 1);
            z = d[i] - d[j];
            e.push_back(make_tuple(v[i], v[j], z));
        }
        while (e.size() < M) {
            int i = rand() % N + 1;
            int j = i + rand() % 101 - 50;
            while (j < 1 || j > N || abs(d[i] - d[j]) > 10000) {
                j = i + rand() % 101 - 50;
            }
            int z = abs(d[i] - d[j]) + rand() % min(5, 10000 - abs(d[i] - d[j]) + 1);
            z = z < 1 ? 1 : z;
            e.push_back(make_tuple(v[i], v[j], z));
        }
        for (int i = 0; i < M; i ++) {
            int j = (rand() << 15 | rand()) % (i + 1);
            swap(e[i], e[j]);
        }
        for (int i = 0; i < M; i ++) {
            if (rand() >> 5 & 1) {
                swap(get<0>(e[i]), get<1>(e[i]));
            }
            fprintf(f, "%d %d %d\n", get<0>(e[i]), get<1>(e[i]), get<2>(e[i]));
        }
        e.clear();
        fclose(f);
        fn = "my-1.exe < data/data" + to_string(T - 1) + ".in > data/data" + to_string(T - 1) + ".out";
        system(fn.c_str());
    }
    return 0;
}