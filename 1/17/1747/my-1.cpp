#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int pn = 15;
const int p[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47};

int N;
int q[15];
int val, cnt;

void dfs(int i, i64 v, int c) {
    if (i == pn) {
        if (cnt < c || cnt == c && val > v) {
            cnt = c, val = v;
        }
    } else {
        for (int &j = q[i] = 0; v <= N; j ++, v *= p[i]) {
            dfs(i + 1, v, c * (j + 1));
            if (i && j == q[i - 1]) break;
        }
    }

}

int main() {
    while (scanf("%d", &N) == 1) {
        dfs(0, 1, 1);
        printf("%d\n", val);
        val = cnt = 0;
    }
    return 0;
}