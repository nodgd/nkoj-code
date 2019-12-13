#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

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

int N;
stack<int> st;

int main() {
    N = read_int();
    for (int i = 1, j = 1; i <= N; i ++) {
        int a = read_int();
        for (; j <= N && (st.empty() || st.top() != a); j ++) {
            st.push(j);
        }
        if (st.top() == a) {
            st.pop();
        } else {
            printf("no\n");
            return 0;
        }
    }
    if (st.size()) {
        printf("no\n");
    } else {
        printf("yes\n");
    }
    return 0;
}