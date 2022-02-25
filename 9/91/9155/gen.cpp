#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int MAX_E = 1000000 + 5;

int N, K, M;
int ver[MAX_N];
struct Edge {
    int x, y;
} edge[MAX_E];
char fn[100];

int main() {
    mt19937 Rand(0x20220210);
    for (int pid = 1; pid <= 10; pid ++) {
        N = pid <= 3 ? 50 :
            pid <= 6 ? 5000 :
            100000;
        K = pid <= 2 ? pid :
            pid == 3 || pid == 9 ? 10 :
            50;
        M = pid <= 3 ? 100:
            pid == 4 || pid == 7 ? N - K :
            pid == 5 || pid == 8 ? N - 1 :
            pid == 6 ? 50000 :
            1000000;
        
        for (int i = 1; i <= N; i ++) ver[i] = i;
        shuffle(ver + K + 1, ver + N + 1, Rand);

        if (pid == 4 || pid == 7) {
            for (int i = 1; i <= M; i ++) {
                int y = K + i;
                int x = Rand() % (y - 1) + 1;
                edge[i] = (Edge){ver[x], ver[y]};
            }
        } else if (pid == 5 || pid == 8) {
            for (int i = 1; i <= M; i ++) {
                int x = i, y;
                do {
                    y = x + 1 + Rand() % (N - x);
                } while (y <= K);
                edge[i] = (Edge){ver[x], ver[y]};
            }
        } else {
            for (int i = 1; i <= M; i ++) {
                int x, y;
                while (1) {
                    x = Rand() % N + 1;
                    y = Rand() % N + 1;
                    if (x >= y) continue;
                    if (y <= K) continue;
                    break;
                }
                edge[i] = (Edge){ver[x], ver[y]};
            }
        }
        shuffle(edge + 1, edge + 1 + M, Rand);

        sprintf(fn, "data/%d.in", pid);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d %d %d\n", N, M, K);
        for (int i = 1; i <= M; i ++) {
            fprintf(f, "%d %d\n", edge[i].x, edge[i].y);
        }
        fclose(f);
    }


    static char cmd[1000];
    system("g++ std1.cpp -o std1.exe -O2 -Wl,--stack=262144000");
    system("g++ std2.cpp -o std2.exe -O2 -Wl,--stack=262144000");
    int sum_t = 0;
    for (int p = 1; p <= 10; p ++) {
        sprintf(cmd, "std1.exe < data/%d.in > std1.out", p);
        system(cmd);
        sprintf(cmd, "std2.exe < data/%d.in > std2.out", p);
        system(cmd);
        system("fc std1.out std2.out");
    }
    printf("sum_t=%d\n", sum_t);
    return 0;
}