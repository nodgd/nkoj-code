#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, M;
int id[MAX_N];

int main() {
    for (int T = 1; T <= 20; T ++) {
        N = T <= 4 ? 100 :
            T <= 8 ? 1000 : 
            T <= 12 ? 10000 :
            100000;
        M = N;
        int W = 1e9;
        for (int i = 1; i <= N; i ++) {
            int j = (rand() << 15 | rand()) % i + 1;
            id[i] = id[j], id[j] = i;
        }
        string fn = "data/data" + to_string(T) + ".in";
        FILE *f = fopen(fn.c_str(), "wb");
        fprintf(f, "%d %d\n", N, M);
        for (int i = 1; i <= M; i ++) {
            int w, k;
            if (T % 4 == 1) {
                k = (rand() << 15 | rand()) % N + 1;
                w = (rand() << 15 | rand()) % W + 1;
            } else if (T % 4 == 2) {
                k = (rand() << 15 | rand()) % (rand() % 2 ? N : (int)sqrt(N)) + 1;
                w = (rand() << 15 | rand()) % W + 1;
            } else if (T % 4 == 3) {
                k = (rand() << 15 | rand()) % (rand() % 2 ? N : (int)sqrt(N)) + 1;
                w = (rand() << 15 | rand()) % (rand() % 2 ? W : (int)sqrt(W)) + 1;
            } else {
                k = (rand() << 15 | rand()) % N + 1;
                if (rand() % 2 && 1ll * k * k > N) k = N / k;
                w = (rand() << 15 | rand()) % (k * k <= N ? W : (int)sqrt(W)) + 1;
                if (1ll * k * k <= N) w = (rand() << 15 | rand()) % (int)(W * 0.4) + W * 0.6;
                else w = min(w + W / 10 * 3, W);
            }
            fprintf(f, "%d %d\n", w, id[k]);
        }
        fclose(f);
    }
    return 0;
}