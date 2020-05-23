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

typedef long long i64;

const int MAX_N = 250000 + 5;
const int MAX_V = 100 + 5;

int N, V;

struct Car {
    int x, v, id;
    inline bool operator < (const Car &b) const {
        return x < b.x || (x == b.x && v < b.v);
    }
};
Car a[MAX_N];

struct HeapNode {
    int dx, dv, k;
    HeapNode(int k_) : k(k_) {
        dx = a[k + 1].x - a[k].x;
        dv = a[k].v - a[k + 1].v;
    }
    inline bool operator < (const HeapNode &b) const {
        int tmp = dx * b.dv - b.dx * dv;
        if (tmp != 0) {
            return tmp > 0;
        } else {
            return k > b.k;
        }
    }
};

void solve_task1() {
    static int cv[MAX_V];
    i64 ans = 0;
    for (int i = N; i >= 1; i --) {
        for (int j = a[i].v - 1; j >= 1; j -= j & -j) {
            ans += cv[j];
        }
        for (int j = a[i].v; j <= V; j += j & -j) {
            cv[j] ++;
        }
    }
    printf("%lld\n", ans % 1000000);
}

void solve_task2() {
    priority_queue<HeapNode> pq;
    for (int i = 1; i < N; i ++) {
        if (a[i].v > a[i + 1].v) {
            pq.push(HeapNode(i));
        }
    }
    for (int k = 1; k <= 10000 && pq.size();) {
        auto tmp = pq.top();
        pq.pop();
        int i = tmp.k;
        if (a[i + 1].x - a[i].x != tmp.dx || a[i].v - a[i + 1].v != tmp.dv) {
            continue;
        }
        printf("%d %d : (%d,%d) %d\n", a[i].id, a[i + 1].id, tmp.dx, tmp.dv, i);
        swap(a[i], a[i + 1]);
        if (i - 1 >= 1 && a[i - 1].v > a[i].v) {
            pq.push(i - 1);
        }
        if (i + 2 <= N && a[i + 1].v > a[i + 2].v) {
            pq.push(i + 1);
        }
        k ++;
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].x = read_int();
        a[i].v = read_int();
        a[i].id = i;
        V = V < a[i].v ? a[i].v : V;
    }
    sort(a + 1, a + 1 + N);
    solve_task1();
    solve_task2();
    return 0;
}