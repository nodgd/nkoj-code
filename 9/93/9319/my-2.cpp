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

const int MAX_N = 150000 + 5;

int N, ans = -1;
struct Node {
    int x, y, z;
    bool operator < (const Node &t) const {
        if (x != t.x) return x < t.x;
        if (y != t.y) return y < t.y;
        return z < t.z;
    }
} a[MAX_N], m;
set<Node> f, g;

Node get_prev(const Node &ay, const Node &az) {
    auto i1 = f.lower_bound(ay);
    auto p1 = i1 == f.begin() ? a[0] : *-- i1;
    auto i2 = g.lower_bound(az);
    auto p2 = i2 == g.begin() ? a[0] : *-- i2;
    return p1.y + p1.z > p2.y + p2.z ? p1 : p2;
}
bool cmp_yz(const Node &u, const Node &v) {
    return u.y + u.z < v.y + v.z;
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].x = read_int(), a[i].y = read_int(), a[i].z = read_int();
    }
    sort(a + 1, a + 1 + N);
    for (int i = 1, j = 1; i <= N; i ++) {
        for (; j < i && a[j].x < a[i].x; j ++) {
            Node ay = (Node) {a[j].y, a[j].y, a[j].z};
            Node az = (Node) {a[j].z, a[j].y, a[j].z};
            if (f.count(ay)) continue;
            if (ay.y < m.y && ay.z > m.z) m.z = ay.z;
            if (ay.y > m.y && ay.z < m.z) m.y = ay.y;
            Node p = get_prev(ay, az);
            Node py = (Node) {p.y, p.y, p.z};
            Node pz = (Node) {p.z, p.y, p.z};
            if (p.y < a[j].y && p.z > a[j].z) {
                m.y = a[j].y, m.z = p.z;
                f.erase(py), g.erase(pz);
            } else if (p.y > a[j].y && p.z < a[j].z) {
                m.y = p.y, m.z = a[j].z;
                f.erase(py), g.erase(pz);
            } else {
                f.insert(ay), g.insert(az);
            }
            for (; f.size() && cmp_yz(*f.begin(), m); f.erase(f.begin()));
            for (; g.size() && cmp_yz(*g.begin(), m); g.erase(g.begin()));
        }
        if (m.y > a[i].y && m.z > a[i].z) {
            ans = max(ans, a[i].x + m.y + m.z);
        }
    }
    printf("%d\n", ans);
    return 0;
}