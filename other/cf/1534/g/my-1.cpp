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

const int MAX_N = 800000 + 5;

int N;
struct Point {
    int x, y;
} p[MAX_N];
bool cmp_by_xy(const Point &a, const Point &b) {
    return a.x + a.y < b.x + b.y;
}

priority_queue<int> fl;
priority_queue<int,vector<int>,greater<int>> fr;
int fd; 
long long fm;

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        p[i].x = read_int(), p[i].y = read_int();
    }
    sort(p + 1, p + 1 + N, cmp_by_xy);
    fl.push(p[1].x), fr.push(p[1].x), fd = 0, fm = 0;
    for (int i = 2; i <= N; i ++) {
        fd += p[i].x - p[i - 1].x + p[i].y - p[i - 1].y;
        if (p[i].x < fl.top()) {
            fm += fl.top() - p[i].x;
            fr.push(fl.top() - fd), fl.pop();
            fl.push(p[i].x), fl.push(p[i].x);
        } else if (p[i].x > fr.top() + fd) {
            fl.push(fr.top() + fd), fr.pop();
            fm += p[i].x - fl.top();
            fr.push(p[i].x - fd), fr.push(p[i].x - fd);
        } else {
            fl.push(p[i].x), fr.push(p[i].x - fd);
        }
    }
    printf("%lld\n", fm);
    return 0;
}