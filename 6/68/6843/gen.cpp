#include <bits/stdc++.h>

using namespace std;

int pid;
char fn[100];
mt19937 Rand(6843 * 6843);

const int MAX_N = 50000 + 5;

int N, a[MAX_N];

void gen1() {
    int A = 100000, B = 200, t;
    for (int i = 1; i <= N; i ++) {
        if (i == 1 || Rand() % 200 == 0) {
            t = Rand() % B + 1;
        }
        a[i] = (Rand() % (A / t) + 1) * t;
    }
    for (int i = 1; i <= 50; i ++) {
        int j = Rand() % N + 1;
        a[j] = Rand() % A + 1;
    }
}
void gen2() {
    static int vis[MAX_N];
    for (int i = 1; i <= N; i ++) {
        vis[i] = 0;
    }
    for (int i = 1; i <= N; ) {
        int t = sqrt(N);
        t = Rand() % t + 1;
        if (vis[t] == -1) continue;
        vector<int> b;
        for (int j = t; j <= N; j += t) {
            if (!vis[j]) {
                b.push_back(j);
            }
        }
        if (b.empty()) vis[t] = -1;
        shuffle(b.begin(), b.end(), Rand);
        for (int j = 0; j < (int)b.size(); j ++) {
            if (Rand() % 5) {
                a[i ++] = b[j];
                vis[b[j]] = 1;
            }
        }
    }
}

int main() {
    for (pid = 1; pid <= 4; pid ++) {
        N = pid == 1 ? 500 : 50000;
        pid == 2 ? gen2() : gen1();
        sprintf(fn, "%d.in", pid);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
        }
        fclose(f);
    }
    return 0;
}