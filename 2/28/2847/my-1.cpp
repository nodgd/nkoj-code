#include <stdio.h>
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
inline int read_string(char* s) {
    char* s0 = s;
    for (char ch = read_char(); ch > ' '; ch = read_char()) {
        *s ++ = ch;
    }
    return s - s0;
}

const int MAX_N = 30000 + 5;
const int MAX_L = 200 + 5;
const int K = 6;

int N, L, S;
char s[MAX_N][MAX_L];
int sl[MAX_L], sr[MAX_L];
int sv[MAX_N][MAX_L][6], *v[MAX_N];
int hlast[54321], hnext[MAX_N], hcnt[MAX_N];
int ans;

bool is_prime(int x) {
    if (x < 2 || x > 2 && (~x & 1)) {
        return false;
    }
    for (int i = 3; i * i <= x; i += 2) {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}
inline int char2int(char c) {
    return
        '0' <= c && c <= '9' ? c - '0' + 1 :
        'A' <= c && c <= 'Z' ? c - 'A' + 11 :
        'a' <= c && c <= 'z' ? c - 'a' + 37 :
        c == '_' ? 63 : 64;
}
bool cmpeq_vec(const int a[], const int b[]) {
    for (int i = 0; i < K; i ++) {
        if (a[i] != b[i]) {
            return false;
        }
    }
    return true;
}
int vec2int(const int v[]) {
    int t = 0;
    for (int i = 0; i < K; i ++) {
        t ^= v[i];
    }
    return t % 54319;
}
void hash_insert(int i) {
    int vv = vec2int(v[i]);
    for (int j = hlast[vv]; j; j = hnext[j]) {
        if (cmpeq_vec(v[i], v[j])) {
            ans += hcnt[j];
            hcnt[j] ++;
            return;
        }
    }
    hcnt[i] = 1, hnext[i] = hlast[vv], hlast[vv] = i;
}
int main() {
    srand(12345);
    N = read_int(), L = read_int(), S = read_int();
    for (int i = 1; i <= N; i ++) {
        char *si = s[i];
        read_string(si + 1);
        for (int j = 1; j <= L; j ++) {
            si[j] = char2int(si[j]);
        }
    }
    for (int k = 0; k < K; k += 2) {
        int b, p;
        do b = 65 + rand() % 36;
        while (!is_prime(b));
        do p = 2e7 - rand();
        while (!is_prime(p));
        for (int i = 1; i <= N; i ++) {
            auto si = s[i];
            auto svi = sv[i];
            for (int j = 1, t = 0; j <= L; j ++) {
                svi[j][k] = t;
                t = (t * b + si[j]) % p;
            }
            for (int j = L, t = 0; j >= 1; j --) {
                svi[j][k + 1] = t;
                t = (t * b + si[j]) % p;
            }
        }
    }
    for (int j = 1; j <= L; j ++) {
        for (int i = 1; i <= N; i ++) {
            v[i] = sv[i][j];
            hash_insert(i);
        }
        for (int i = 1; i <= N; i ++) {
            hlast[vec2int(v[i])] = 0;
        }
    }
    printf("%d\n", ans);
    return 0;
}