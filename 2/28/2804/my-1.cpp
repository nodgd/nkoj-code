#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int MAX_SEG = 1 << 18 | 5;

int A, a[MAX_N];
int B, b[MAX_N];
int f[MAX_N];
char s[MAX_N];
int ans;

void read(int &n, int x[]) {
    scanf("%s", s + 1);
    int len = strlen(s + 1), y = 0;
    n = 0;
    for (int i = 1; i <= len; i ++) {
        if (s[i] == '1') {
            n ++;
            f[n] = y ? n - 1 : f[n - 1];
            y = 0;
        } else if (s[i] == '2') {
            n ++;
            f[n] = y ? f[n - 1] : n - 1;
            y = 1;
        } else if (s[i] == 'U') {
            if (f[n] == n - 1) {
                y ^= 1;
            } else {
                f[n - 1] = f[n];
            }
            n --;
        } else if (s[i] == 'L') {
            int k = y ? n : f[n];
            f[k] ^= f[k - 1] ^ k - 1;
            y ^= 1;
        } else if (s[i] == 'R') {
            int k = y ? f[n] : n;
            f[k] ^= f[k - 1] ^ k - 1;
            y ^= 1;
        }
    }
    for (int i = n; i >= 1; i = f[i]) {
        for (int j = i; j > f[i]; j --) {
            x[j] = y;
        }
        y ^= 1;
    }
}

int main() {
    read(A, a);
    read(B, b);
    ans = A + B;
    for (int i = 1, d = 0; i <= A && i <= B; i ++) {
        d = d * 2 + a[i] - b[i];
        if (d > ans) break;
        ans = min(ans, A + B - i - i + abs(d));
    }
    printf("%d\n", ans);
    return 0;
}