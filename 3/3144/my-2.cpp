#include <cstdio>
#include <algorithm>

using namespace std;

const int MAX_N = 300000 + 5;
const int MAX_BUFFER = 1 << 20;

char read_buffer[MAX_BUFFER];
char* read_ptr = read_buffer;
char* read_end = read_buffer;

inline char read_char() {
    if (read_ptr == read_end) {
        read_end = read_buffer + fread(read_buffer, 1, MAX_BUFFER, stdin);
        read_ptr = read_buffer;
    }
    return *read_ptr ++;
}

inline int read_int() {
    bool flag = false;
    char c = read_char();
    while (c != '-' && (c < '0' || c > '9')) {
        c = read_char();
    }
    if (c == '-') {
        flag = true;
        c = read_char();
    }
    int x = 0;
    while ('0' <= c && c <= '9') {
        x = x * 10 + (c - '0');
        c = read_char();
    }
    return flag ? -x : x;
}

int N, M;
int a[MAX_N];

int binary_search(int x) {
    int l = 1, r = N;
    while (l < r) {
        int m = (l + r) / 2;
        if (a[m] < x) {
            l = m + 1;
        } else {
            r = m;
        }
    }
    return l;
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    sort(a + 1, a + 1 + N);
    a[++ N] = 0x7fffffff;
    for (int i = 1; i <= M; i ++) {
        int x, ans = -1;
        x = read_int();
        int j = binary_search(x);
        if (j == N || (j > 1 && x - a[j - 1] <= a[j] - x)) {
            j --;
        }
        printf("%d%c", a[j], i < M ? ' ' : '\n');
    }
    return 0;
}