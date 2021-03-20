#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int col[MAX_N], cnt[MAX_N];
int a[MAX_N], D, dep[MAX_N];

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    int N = 100000;
    int Q = 100000;
    int C = 0;
    for (int i = 1, k; i <= N; i += k) {
        for (k = min(5, N - i + 1); k > 1 && rand() % 2 == 0; k --);
        cnt[++ C] = k;
        for (int j = 0; j < k; j ++) col[i + j] = C;
    }
    if (C < 3) return -1;
    freopen("data/data13.in", "wb", stdout);
    printf("%d %d\n", N, Q);
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        j += i > 1 && j == 1;
        a[i] = a[j], a[j] = i;
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", col[a[i]], i < N ? ' ' : '\n');
    }
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (i > N * 0.25) j = i - 1 - rand() % 2;
        if (i > N * 0.50) j = rand() % 5;
        if (i > N * 0.75) 
            j = (rand() << 15 | rand()) % (i - 1) + 1;
        j = min(max(j, 1), i - 1);
        dep[i] = dep[j] + 1;
        D = max(D, dep[i]);
        printf("%d %d\n", a[i], a[j]);
    }
    fprintf(stderr, "C=%d, D=%d\n", C, D);
    double s1 = 0, s2 = 0;
    auto reduce = [] (int &na, int &nb, int &nc) {
        if (na) na --;
        else if (nb) nb --;
        else nc --;
    };
    for (int i = 1; i <= Q; i ++) {
        int a, b, c, na, nb, nc;
        do {
            a = (rand() << 15 | rand()) % C + 1;
            b = (rand() << 15 | rand()) % C + 1;
            c = (rand() << 15 | rand()) % C + 1;
        } while (a == b || a == c || b == c);
        // na = rand() % (cnt[a] + 1);
        // nb = rand() % (cnt[b] + 1);
        // nc = rand() % (cnt[c] + 1);
        na = cnt[a], nb = cnt[b], nc = cnt[c];
        if (rand() % 6) {
            while (na + nb + nc && rand() % 5) {
                int ty = rand() % 3;
                if (ty == 0) reduce(na, nb, nc);
                else if (ty == 1) reduce(nb, nc, na);
                else reduce(nc, na, nb);
            }
        }
        printf("%d %d %d %d %d %d\n", a, na, b, nb, c, nc);
        int tmp = (na + 1) * (nb + 1) * (nc + 1);
        s1 += tmp, s2 += tmp * tmp;
    }
    s1 /= 8e6, s2 /= 1e8;
    fprintf(stderr, "s1=%.8lf, s2=%.8lf\n", s1, s2);
    return 0;
}