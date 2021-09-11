#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const double EPS = 1e-5;

int P, N, T, W, H;
int A, B, t[MAX_N], x[MAX_N], y[MAX_N], c[MAX_N];

int main() {
    srand(13579);
    for (int i = 1; i < 1e9; i += rand());
    
    for (P = 1; P <= 8; P ++) {
        N = P == 1 ? 1 :
            P <= 7 ? 100 :
            100000;
        W = 1000, H = 1000;
        T = P == 1 ? 100:
            100000;
        (P & 1 ? W : H) -= rand() % 100;

        A = rand() % (W + 1);
        B = rand() % (W + 1);
        for (int i = 1; i <= T; i ++) c[i] = 0;
        for (int i = 1; i <= N; i ++) {
            do t[i] = (rand() << 15 | rand()) % T + 1;
            while (c[t[i]] >= 2);
            c[t[i]] ++;
            x[i] = (rand() << 15 | rand()) % (W + 1);
            y[i] = (rand() << 15 | rand()) % (H + 1);
        }
        sort(t + 1, t + 1 + N);
        if (P == 2) {
            for (int i = 1; i <= N; i ++) {
                y[i] = y[1];
            }
        } else if (P == 3) {
            for (int i = 1; i <= N; i ++) {
                y[i] = y[i] & 1 ? 0 : H;
            }
        } else {
            for (int i = 1, j; i <= 5 && N > 10; i ++) {
                do j = (rand() << 15 | rand()) % (N - 1) + 2;
                while (t[j - 1] == t[j - 2]);
                t[j] = t[j - 1];
            }
        }
        if (P != 5) {
            for (int i = 1; i <= N; i ++) {
                while (t[i] == t[i - 1]) {
                    bool flag = 0;
                    if (y[i] == y[i - 1]) flag = 1;
                    double x0 = x[i] + 1.0 * (x[i - 1] - x[i]) / (y[i - 1] - y[i]) * (0 - y[i]);
                    if (x0 < 0 + EPS || x0 > W - EPS) flag = 1;
                    double xh = x[i] + 1.0 * (x[i - 1] - x[i]) / (y[i - 1] - y[i]) * (H - y[i]);
                    if (xh < 0 + EPS || xh > W - EPS) flag = 1;
                    if (!flag) break;
                    x[i - 1] = (rand() << 15 | rand()) % (W + 1);
                    y[i - 1] = (rand() << 15 | rand()) % (H + 1);
                    x[i] = (rand() << 15 | rand()) % (W + 1);
                    y[i] = (rand() << 15 | rand()) % (H + 1);
                }
            }
        }
        if (P == 6) {
            int i = (rand() << 15 | rand()) % (N - 2) + 2;
            t[i - 1] = t[i + 1] = t[i];
            while ((x[i - 1] - x[i]) * (y[i + 1] - y[i]) - (x[i + 1] - x[i]) * (y[i - 1] - y[i]) == 0) {
                x[i] = (rand() << 15 | rand()) % (W + 1);
                y[i] = (rand() << 15 | rand()) % (H + 1);
            }
        } else if (P == 7) {
            int i = (rand() << 15 | rand()) % (N - 1) + 1;
            t[i + 1] = t[i];
            y[i + 1] = y[i];
            while (x[i + 1] == x[i]) {
                x[i] = (rand() << 15 | rand()) % (W + 1);
            }
        }

        const char fn[][100] = {
            "data/data1-5pts.in",
            "data/data2-20pts.in",
            "data/data3-25pts.in",
            "data/data4-20pts.in",
            "data/data5-3pts.in",
            "data/data6-3pts.in",
            "data/data7-4pts.in",
            "data/data8-20pts.in",
        };
        FILE *fo = fopen(fn[P - 1], "w");
        fprintf(fo, "%d %d %d\n", N, W, H);
        fprintf(fo, "%d %d\n", A, B);
        for (int i = 1; i <= N; i ++) {
            assert(1 <= t[i] && t[i] <= T && t[i - 1] <= t[i]);
            assert(0 <= x[i] && x[i] <= W);
            assert(0 <= y[i] && y[i] <= H);
            fprintf(fo, "%d %d %d\n", t[i], x[i], y[i]);
        }
        fclose(fo);
    }
    return 0;
}