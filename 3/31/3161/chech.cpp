#include <bits/stdc++.h>

using namespace std;

int N, M;
int a[1000 + 5];
map<int, int> b;

int main() {
    for (int T = 1; T <= 10; T ++) {
        static char fn[100];
        sprintf(fn, "data/data%d.in", T);
        FILE* f = fopen(fn, "r");
        fscanf(f, "%d", &N);
        M = N * (N - 1) >> 1;
        for (int i = 1; i <= M; i ++) {
            int d;
            fscanf(f, "%d", &d);
            if (b.count(d)) {
                b[d] ++;
            } else {
                b[d] = 1;
            }
        }
        fclose(f);
        sprintf(fn, "data/data%d.out", T);
        f = fopen(fn, "r");
        for (int i = 1; i <= N; i ++) {
            fscanf(f, "%d", &a[i]);
        }
        fclose(f);

        bool ok1 = true;
        for (int i = 1; i <= N; i ++) {
            if (a[i] + a[N + 1 - i] != a[N]) {
                ok1 = false;
                break;
            }
        }

        bool ok2 = true;
        for (int i = 1; i <= N; i ++) {
            for (int j = i + 1; j <= N; j ++) {
                int d = a[j] - a[i];
                if (!b.count(d) || b[d] == 0) {
                    ok2 = false;
                    break;
                }
                b[d] --;
            }
        }
        printf("Test Case %d: ok1=%d ok2=%d\n", T, (int) ok1, (int) ok2);
    }



}