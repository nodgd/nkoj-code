#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;

int n, m, x[MAX_N], y[MAX_N];

int main() {
    FILE *f = fopen("INPUT.TXT", "r");
    fscanf(f, "%d\n", &n);
    fclose(f);

    f = fopen("OUTPUT.TXT", "r");
    if (fscanf(f, "%d", &m) != 1 || m != n / 2 + 1) {
        printf("0\nA");
        return 0;
    }
    set<pair<int,int>> s;
    for (int i = 1; i <= n; i ++) {
        if (fscanf(f, "%d%d", &x[i], &y[i]) != 2) {
            printf("0\nB");
            return 0;
        }
        if (x[i] < 1 || x[i] > m || y[i] < 1 || y[i] > m) {
            printf("0\nC");
            return 0;
        }
        if (s.count(make_pair(x[i], y[i]))) {
            printf("0\nD");
            return 0;
        }
        s.insert(make_pair(x[i], y[i]));
        for (int j = 1; j < i; j ++) {
            int t = abs(x[i] - x[j]) + abs(y[i] - y[j]);
            if (t < i - j) {
                printf("0\nE");
                return 0;
            }
        }
    }
    printf("1\n");
    return 1;
}