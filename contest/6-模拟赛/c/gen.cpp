#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int a[MAX_N], pa[MAX_N];

int main(int argc, char** argv) {
    int T;
    assert(argc == 2);
    sscanf(argv[1], "%d", &T);
    srand(T * 233 + 666);
    for (int i = 0; i < 1e9; i += rand());
    int N;
    if (T == 1) N = 80;
    else if (T == 2) N = 100;
    else if (T == 3) N = 800;
    else if (T == 4) N = 1000;
    else N = 100000 - rand() % 100;
    int A = 1000000000 + 1;

    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 ^ rand()) % i + 1;
        a[i] = a[j];
        a[j] = i;
    }
    for (int i = 1; i <= N; i ++) {
        pa[a[i]] = i;
    }
    for (int i = 1; i <= N / 5; i ++) {
        int j = a[N / 5 * 2 - i];
        swap(a[pa[i]], a[pa[j]]);
        swap(pa[i], pa[j]);
    }
    int R = a[1];
    string fn = "data/garbage" + to_string(T) + ".in";
    FILE* f = fopen(fn.c_str(), "w");
    fprintf(f, "%d %d\n", N, a[1]);
    int t0 = (rand() << 15 ^ rand()) % A;
    int td = A / (N / 5 * 2);
    for (int i = 1; i <= N; i ++) {
        int t = (rand() << 15 ^ rand()) % A;
        if (i <= N / 5) t = A - td * i - rand() % td;
        while (rand() % 3 == 0) t /= 10;
        if (T == 7 || T == 8) t = t0;
        fprintf(f, "%d%c", t, i < N ? ' ' : '\n');
    }
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (i >= N / 5) j = i - 1;
        if (i >= N / 5 * 2) j = i - 1 - rand() % 10;
        if (i >= N / 5 * 3) j = N / 5 * 2 - 233 - rand() % 3;
        if (i >= N / 5 * 4) j = (rand() << 15 ^ rand()) % (i - 1) + 1;
        if (T == 5 || T == 6) j = i - 1;
        fprintf(f, "%d %d\n", a[i], a[j]);
    }
    fclose(f);
    return 0;
}