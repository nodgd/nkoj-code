#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

const int MAX_N = 2000 + 5;

int N, M, ah, bh;
int a[MAX_N], b[MAX_N];

int get_min_str(int s[]) {
    int i = 1, j = 2, k = 0;
    while (i <= N && j <= N) {
        for (k = 0; k <= N && s[i + k] == s[j + k]; k ++);
        if (k > N) {
            break;
        }
        (s[i + k] < s[j + k] ? j : i) += k + 1;
        j += i == j;
    }
    return min(i, j);
}
int array_cmp(int s[], int t[]) {
    for (int i = 1; i <= N; i ++) {
        if (s[i] != t[i]) {
            return s[i] < t[i] ? -1 : 1;
        }
    }
    return 0;
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = a[i + N] = read_int();
    }
    ah = get_min_str(a);
    for (int k = 1; k <= M; k ++) {
        for (int i = 1; i <= N; i ++) {
            b[i] = b[i + N] = read_int();
        }
        bh = get_min_str(b);
        if (array_cmp(a + ah, b + bh)) {
            printf("%d ", k);
        }
    }
    printf("\n");
    return 0;
}