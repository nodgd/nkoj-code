#include <bits/stdc++.h>
#include <ext/rope>

using namespace std;
using namespace __gnu_cxx;

const int MAX_N = 200000 + 5;

int N;
char a[MAX_N], b[MAX_N];

//操作次数==K
void gen6(int K) {
    for (int i = 1; i <= N; i ++) {
        a[i] = rand() % 2 + '0';
        b[i] = a[i];
    }
    rope<char> A0, A1;
    A0 = b + 1;
    reverse(b + 1, b + 1 + N);
    A1 = b + 1;
    for (int i = 1; i <= K; i ++) {
        int p = (rand() << 15 | rand()) % N + 1;
        p += p & 1;
        rope<char> t0 = A0.substr(0, p);
        rope<char> t1 = A1.substr(N - p, p);
        A0.replace(0, p, t1);
        A1.replace(N - p, p, t0);
    }
    for (int i = 1; i <= N; i ++) {
        b[i] = A0[i - 1];
    }
}
//输出并清空
void write() {
    FILE *f = fopen("datax.in", "w");
    fprintf(f, "%s\n%s\n", a + 1, b + 1);
    fclose(f);
    for (int i = 1; i <= N; i ++) a[i] = b[i] = 0;
}


int main() {
    if (1) {
        int x = 0;
        FILE *f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
        srand(x);
    } else {
        srand(12345);
    }
    for (int i = 1; i < 1e9; i += rand());

    N = 6, gen6(N), write();

    fprintf(stderr, "gen_clock=%d\n", clock());
    return 0;
}