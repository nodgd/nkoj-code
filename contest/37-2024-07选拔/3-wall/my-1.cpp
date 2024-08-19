#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;

struct Vec {
    int x, y;
    Vec() : x(0), y(0) {}
    Vec(int x_, int y_) : x(x_), y(y_) {}
    Vec operator + (const Vec &t) const {
        return Vec(x + t.x, y + t.y);
    }
    bool operator < (const Vec &t) const {
        return x * t.y - t.x * y > 0;
    }
};
struct PairVec {
    Vec a, b;
    PairVec() {}
    PairVec(const Vec &a_, const Vec &b_) : a(a_), b(b_) {}
    bool operator < (const PairVec &t) const {
        int u = a.x + a.y + b.x + b.y;
        int v = t.a.x + t.a.y + t.b.x + t.b.y;
        if (u != v) return u > v;
        u = max(a.x + b.x, a.y + b.y);
        v = max(t.a.x + t.b.x, t.a.y + t.b.y);
        return u > v;
    }
};

int N;
priority_queue<PairVec> pq;
Vec c[MAX_N];

int main() {
    scanf("%d", &N);
    pq.push((PairVec){Vec(1, 0), Vec(0, 1)});
    int x = 0, y = 0;
    for (int i = 0; i < N; i ++) {
        PairVec p = pq.top();
        pq.pop();
        c[i] = p.a + p.b;
        y += c[i].y;
        pq.push(PairVec(p.a, c[i]));
        pq.push(PairVec(c[i], p.b));
    }
    sort(c, c + N);
    for (int i = 0; i <= N; i ++) {
        printf("%d %d\n", x, y);
        x += c[i].x;
        y -= c[i].y;
    }
    return 0;
}