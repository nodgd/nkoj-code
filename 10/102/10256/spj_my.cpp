#include <bits/stdc++.h>

using namespace std;

typedef double f64;
const int MAX_N = 1000 + 5;

int N;
f64 x[MAX_N], y[MAX_N];
int a[MAX_N], b[MAX_N];

f64 dis(int i, int j) {
    return sqrt((x[i] - x[j]) * (x[i] - x[j]) + (y[i] - y[j]) * (y[i] - y[j]));
}

int main(int argc, char* argv[]) {
    FILE *fin = fopen(argv[1], "r");
    FILE *fout = fopen(argv[2], "r");
    FILE *fans = fopen(argv[3], "r");
    fscanf(fin, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%lf%lf", &x[i], &y[i]);
        fscanf(fout, "%d", &a[i]);
        fscanf(fans, "%d", &b[i]);
    }
    f64 p = 0, q = 0;
    for (int i = 2; i <= N; i ++) {
        p += dis(a[i - 1], a[i]);
        q += dis(b[i - 1], b[i]);
    }
    printf("p=%.16f, q=%.16lf\n", p, q);
    if (abs(p - q) / max(abs(p), abs(q)) > 1e-10) {
        printf("wrong answer\n");
    } else {
        printf("accepted\n");
    }
    return 0;
}