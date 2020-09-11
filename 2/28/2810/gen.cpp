#include <bits/stdc++.h>

using namespace std;

int a[200000 + 5], fath[200000 + 5];
int e[300000 + 5][2];

int get_fath(int u) {
    return fath[u] == u ? u : fath[u] = get_fath(fath[u]);
}

int main() {
    srand(time(0));
    freopen("data5.in", "w", stdout);
    int N = 100000;
    int M = 300000;
    int Q = 200000;
    printf("%d %d %d\n", N, M, Q);
    for (int i = 1; i <= M; i ++) {
        int u = (rand() << 15 | rand()) % N + 1;
        int v = (rand() << 15 | rand()) % N + 1;
        printf("%d %d\n", u, v);
        e[i][0] = u;
        e[i][1] = v;
    }
    int n = N, id = N;
    for (int i = 1; i <= N << 1; i ++) {
        a[i] = i;
        fath[i] = i;
    }
    for (int i = 1; i <= Q; i ++) {
        int u, v;
        if (rand() % 3 == 0) {
            do {
                u = (rand() << 15 | rand()) % n + 1;
                v = (rand() << 15 | rand()) % n + 1;
                v = n;
            } while (u == v);
            printf("0 %d %d\n", a[u], a[v]);
            swap(u, u > v ? v : u);
            fath[a[u]] = fath[a[v]] = ++ id;
            a[v] = a[n --];
            a[u] = a[n --];
            a[++ n] = id;
        } else if(rand() % 2 == 0) {
            u = (rand() << 15 | rand()) % n + 1;
            v = (rand() << 15 | rand()) % n + 1;
            printf("1 %d %d\n", a[u], a[v]);
        } else {
            int k = (rand() << 15 | rand()) % M + 1;
            u = get_fath(e[k][0]);
            v = get_fath(e[k][1]);
            printf("1 %d %d\n", u, v);
        }
    }
    return 0;
}