long long ans = 0;

#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline long long read_int() {
    long long x = 0;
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
inline int read_string(char* s) {
    char* s0 = s;
    for (char ch = read_char(); ch > ' '; ch = read_char()) {
        *s ++ = ch;
    }
    return s - s0;
}

char buf[1 << 20];
void judge_exit(int sco) {
    printf("%d\n", sco);
    exit(0);
}

const int MAX_N = 1000000 + 5;

int N;
long long b[MAX_N], p[MAX_N], u[MAX_N];

int main() {
    freopen("input.txt", "r", stdin);
    N = read_int();
    for (int i = 1; i <= N; i ++) b[i] = read_int();
    for (int i = 1; i < N; i ++) p[i] = read_int();
    for (int i = 1; i < N; i ++) u[i] = read_int();
    fclose(stdin);
    rp = rt = rb;

    freopen("output.txt", "r", stdin);
    read_string(buf);
    if (strcmp(buf, "YES")) judge_exit(0);
    long long cost = read_int();
    if (cost != ans) judge_exit(0);
    for (int i = 1; i < N; i ++) {
        long long x = read_int(), y = read_int(), z = read_int();
        if (x + y + z != p[i]) judge_exit(0);
        b[i] -= x, b[i + 1] -= z;
        if (b[i] < 0 || b[i + 1] < 0) judge_exit(0);
        cost -= y;
    }
    if (cost) judge_exit(0);
    judge_exit(1);
}