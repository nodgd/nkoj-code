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

const int MAX_N = 1000 + 5;
const int V = 1000;
const int MAX_SEG = 1 << 11 | 5;

int N, M;
struct SegmentTree {
    struct SegmentNode {
        int sum, lazy;
    };
    SegmentNode node[MAX_SEG];


};
SegmentTree seg[MAX_N];

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        int op = read_int();
        int l = read_int();
        int r = read_int();
        int v = read_int();
        if (op == 1) {
            for (int i = l; i <= r; i ++) {
                tr[
            }
        }
    }



}