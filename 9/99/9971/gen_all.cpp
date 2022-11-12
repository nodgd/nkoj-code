#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9971);
int pid;
char fn[100];

const int MAX_N = 500000 + 5;

int N, h[MAX_N];

void gen(int N_, string ty) {
    N = N_;
    int H = 1e9;
    for (int i = 1; i <= N; i ++) {
        do {
            h[i] = Rand();
        } while (h[i] < 0 || h[i] > H);
        if (ty == "2" && i > 2 && Rand() % 3 != 0) {
            int j = Rand() % (i - 1) + 1;
            h[i] = h[j];
        }
    }
    if (ty == "3") {
        sort(h + 1, h + 1 + N);
    } else if (ty == "4") {
        int m = Rand() % N + 1;
        sort(h + 1, h + m, greater<int>());
        sort(h + 1 + m, h + 1 + N);
    } else if (ty == "5") {
        for (int i = 1; i <= 10; i ++) {
            int l, r;
            do {
                l = Rand() % N + 1;
                r = l + Rand() % (N / 10) + 1;
            } while (r > N);
            if (Rand() & 1) {
                sort(h + l, h + r + 1);
            } else {
                sort(h + l, h + r + 1, greater<int>());
            }
        }
    }

    if (N == 2) {
        if (h[1] == h[2]) {
            do {
                h[1] = Rand() % H + 1;
            } while (h[1] < 1 || h[1] > H || h[1] == h[2]);
        }
    } else if (N >= 3) {
        int hmax = 0, hmin = 1e9 + 1;
        for (int i = 1; i <= N; i ++) {
            hmax = max(hmax, h[i]);
            hmin = min(hmin, h[i]);
        }
        assert(hmax - hmin >= 2);
        int pmax = 0, pmin = 0;
        do {
            pmax = Rand() % N + 1;
        } while (h[pmax] != hmax);
        do {
            pmin = Rand() % N + 1;
        } while (h[pmin] != hmin);
        for (int i = 1; i <= N; i ++) {
            if (h[i] == hmax && i != pmax || h[i] == hmin && i != pmin) {
                h[i] = Rand() % (hmax - hmin - 1) + hmin + 1;
            }
        }
    }

    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", h[i], i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.ans", pid, pid);
    system(fn);

    if (N >= 2) {
        sort(h + 1, h + 1 + N);
        assert(h[1] < h[2]);
        assert(h[N - 1] < h[N]);
    }
}

int main() {
    gen(1, "1");
    gen(2, "2");
    gen(1000, "3");
    gen(1000, "4");
    gen(1000, "5");
    gen(500000, "1");
    gen(500000, "2");
    gen(500000, "3");
    gen(500000, "4");
    gen(500000, "5");
    return 0;
}