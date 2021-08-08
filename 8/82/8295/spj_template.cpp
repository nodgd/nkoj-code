#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <sstream>

using namespace std;

typedef unsigned long long u64;
const int N = 200000;
const int MAX_N = N + 5;
const u64 V = 1e18;

stringstream ss;
void init_test_data();
void judge_exit(int sco) {
    printf("%d\n", sco);
    exit(0);
}

int M;
u64 a[MAX_N];
struct Expr {
    int op, i, j, k;
    void read(FILE *f);
    void run();
} e[MAX_N];
void Expr::read(FILE *f) {
    if (fscanf(f, "%1[<+] %d %d %d\n", &op, &i, &j, &k) != 4) judge_exit(0);
    if (i < 0 || i > N || j < 0 || j > N || k < 0 || k > N) judge_exit(0);
}
void Expr::run() {
    if (op == '+' && a[i] >= V * 8 && a[i] - V * 8 + a[j] > V * 2) judge_exit(0);
    a[k] = op == '+' ? a[i] + a[j] : a[i] < a[j];
}

void read_code() {
    FILE *fout = fopen("output.txt", "r");
    if (fscanf(fout, "%d\n", &M) != 1 || M < 1 || M > N) judge_exit(0);
    for (int i = 1; i <= M; i ++) e[i].read(fout);
    fclose(fout);
}
void test_all() {
    while (!ss.eof()) {
        u64 a0, a1;
        ss >> a0 >> a1;
        a[0] = a0, a[1] = a1;
        for (int i = 2; i <= N; i ++) a[i] = 0;
        for (int i = 1; i <= M; i ++) e[i].run();
        if (a[2] != a0 * a1) judge_exit(0);
    }
}
int main() {
    read_code();
    init_test_data();
    test_all();
    judge_exit(1);
    return 0;
}

