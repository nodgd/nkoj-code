#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;

int pid;
char fn[100];
int N, Z;
const int MAX_N = 100000 + 5;
char s[MAX_N];

FILE* new_file() {
    sprintf(fn, "%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    return f;
}
void gen1() {
    for (int i = 1; i <= N; i ++) {
        s[i] = Rand() % Z + 'a';
    }
    s[N + 1] = 0;
    int k1 = Rand() % N + 1;
    int k2 = Rand() % N + 1;

    FILE *f = new_file();
    fprintf(f, "%s\n%d %d\n", s + 1, k1, k2);
    fclose(f);
}
void gen2() {
    for (int i = 1; i <= N; i ++) {
        s[i] = Rand() % Z + 'a';
    }
    for (int i = 1; i <= 20; i ++) {
        int p = Rand() % (N * 2 / 3) + 1;
        int q = Rand() % (N * 2 / 3) + 1;
        int len = Rand() % (N - max(p, q) + 1) + 1;
        for (int j = 0; j < len; j ++) {
            s[p + j] = s[q + j];
        }
    }
    s[N + 1] = 0;
    int k1 = Rand() % N + 1;
    int k2 = Rand() % N + 1;

    FILE *f = new_file();
    fprintf(f, "%s\n%d %d\n", s + 1, k1, k2);
    fclose(f);
}
void gen3(int L) {
    for (int i = 1; i <= N; i ++) {
        if (i == 1 || Rand() % L == 0) {
            s[i] = Rand() % Z + 'a';
        } else {
            s[i] = s[i - 1];
        }
    }
    s[N + 1] = 0;
    int k1 = Rand() % (L * 2) + 1;
    int k2 = Rand() % (L * 2) + 1;

    FILE *f = new_file();
    fprintf(f, "%s\n%d %d\n", s + 1, k1, k2);
    fclose(f);
}
void gen4() {
    for (int i = 1; i <= N; i ++) {
        if (i == 1) {
            s[i] = Rand() % Z + 'a';
        } else {
            s[i] = s[i - 1];
        }
    }
    s[N + 1] = 0;
    int k1 = N, k2 = N;

    FILE *f = new_file();
    fprintf(f, "%s\n%d %d\n", s + 1, k1, k2);
    fclose(f);
}

int main() {
    Rand.seed(9183);

    N = 1000, Z = 26;
    gen1(), gen2(), gen3(100);

    N = 100000, Z = 26;
    gen1(), gen2(), gen2(), gen2();
    gen3(10), gen3(1000), gen3(30000);

    gen4();

    return 0;
}