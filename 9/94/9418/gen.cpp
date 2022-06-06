#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9418);
int pid;
char fn[100];

const int MAX_N = 100000 + 5;

int N, A;
int a[MAX_N], p[MAX_N];
pair<int,int> e[MAX_N];

void gen_write() {
    sprintf(fn, "%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 2; i <= N; i ++) {
        fprintf(f, "%d %d\n", e[i].first, e[i].second);
    }
    fclose(f);
}
void gen_rand() {
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % A + 1;
        p[i] = i;
    }
    shuffle(p + 1, p + 1 + N, Rand);
    for (int i = 2; i <= N; i ++) {
        int x = i;
        int y = Rand() % (i - 1) + 1;
        if (Rand() & 1) swap(x, y);
        e[i] = make_pair(p[x], p[y]);
    }
    shuffle(e + 2, e + 1 + N, Rand);
    gen_write();
}
void gen_line() {
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % A + 1;
    }
    for (int i = 1; i <= 20; i ++) {
        int l = Rand() % N + 1;
        int r = Rand() % N + 1;
        if (l > r) swap(l, r);
        sort(a + l, a + r + 1);
    }
    for (int i = 2; i <= N; i ++) {
        e[i] = make_pair(i - 1, i);
    }
    gen_write();
}
void gen_line_star() {
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % A + 1;
        p[i] = i;
    }
    shuffle(p + 1, p + 1 + N, Rand);
    for (int i = 2; i <= N; i ++) {
        int x = i;
        int y = i <= N * 0.5 ? 1 : i - 1;
        if (Rand() & 1) swap(x, y);
        e[i] = make_pair(p[x], p[y]);
    }
    shuffle(e + 2, e + N + 1, Rand);
    gen_write();
}
void gen_mix() {
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % A + 1;
        p[i] = i;
    }
    shuffle(p + 1, p + 1 + N, Rand);
    for (int i = 2; i <= N; i ++) {
        int x = i;
        int y = i >> 1;
        if (i > N * 0.25) y = Rand() % 3 + 1;
        if (i > N * 0.50) y = i - 1;
        if (i > N * 0.75) y = Rand() % (i - 1) + 1;
        if (Rand() & 1) swap(x, y);
        e[i] = make_pair(p[x], p[y]);
    }
    shuffle(e + 2, e + N + 1, Rand);
    gen_write();
}


int main() {
    N = 10, A = 10;
    gen_rand();
    N = 20, A = 20;
    gen_rand();

    N = 1e5, A = 1e9;
    gen_line();
    gen_line_star();
    gen_mix();
    gen_mix();
}