#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const double PI = acos(-1);

int N, X, Y;
char fn[100];

int main() {
    mt19937 Rand(0x909f909f);
    for (int pid = 1; pid <= 20; pid ++) {
        printf("pid=%d\n", pid);
        N = pid <= 4 ? 100 : 
            pid <= 6 ? 500 :
            pid <= 8 ? 5000 :
            100000;
        X = pid <= 6 ? 1000 :
            pid <= 8 ? 500000 :
            30000000;
        Y = 1000;

        sprintf(fn, "data/%d.in", pid);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            int op = Rand() % 21;
            if (11 <= pid && pid <= 14) op = Rand() % 20;
            if (i == 1) op = 0;
            if (op < 10) {
                int a = Rand() % X + 1;
                int b = Rand() % X + 1;
                int c = Rand() % Y + 1;
                if (pid != 5 && pid != 7 && pid != 9 && pid != 10) {
                    double s, x, y;
                    while (1) {
                        s = 1.0 * Rand() / Rand.max();
                        s = s * PI * 0.5;
                        x = 1 - cos(s);
                        y = sin(s) / X * Y;
                        a = Rand() % X + 1;
                        b = a * x;
                        c = a * y;
                        if (b < 1 || b > X) continue;
                        if (c < 1 || c > Y) continue;
                        break;
                    }
                    if (Rand() % 10 == 0 && c >= 5) {
                        c = Rand() % c + 1;
                    }
                }
                if (pid == 1 || pid == 2) b = a;
                if (~pid & 1) swap(a, b);
                fprintf(f, "add %d %d %d\n", a, b, c);
            } else if (op <= 20) {
                int a = Rand() % X + 1;
                int b = Rand() % X + 1;
                if (pid == 3 || pid == 4) b = a;
                fprintf(f, "buy %d %d\n", a, b);
            } else {
                int k = i - 1 - Rand() % 20;
                if (i > N * 0.5 && i < 0.75) k = Rand() % (i - 1) + 1;
                k = max(k, 1);
                fprintf(f, "return %d\n", k);
            }
        }
        fclose(f);
    }
    return 0;
}