#include <cstdio>

using namespace std;

const int MAX_N = 100000 + 5;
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

int N, M, sum = 0, ans = 0, a[MAX_N];

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1, j = 0; i <= N; ans += sum == M, i ++) 
        for (sum += a[i] = read_int(); sum > M; sum -= a[j ++]);
    printf("%d\n", ans);
    return 0;
}