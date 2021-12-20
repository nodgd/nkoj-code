#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline char read_token() {
    char ch = read_char();
    while (ch <= ' ') {
        ch = read_char();
    }
    return ch;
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

typedef double f64;
const int MAX_N = 100000 + 5;
const f64 EPS = 1e-10;
const f64 PI = 3.1415926535897932384626433832795;

struct Point {
    f64 x, y;
};

int Q, N;
Point o, a[MAX_N];
f64 aw[MAX_N];
set<pair<f64,int>> s;
int ans1, ans2, ans3 = 1;

void read(Point &p) {
    int x = read_int();
    int y = read_int();
    int z = read_int() + x + y;
    p.x = 1.0 * x / z;
    p.y = 1.0 * y / z;
}
int find_this(f64 t) {
    if (s.empty()) return 0;
    auto it = s.lower_bound(make_pair(t - EPS, 0));
    if (it == s.end()) it = s.begin();
    return abs(it->first - t) < EPS ? it->second : 0;
}
int find_next(f64 t) {
    if (s.empty()) return 0;
    auto it = s.upper_bound(make_pair(t + EPS, 0));
    if (it == s.end()) it = s.begin();
    return it->second;
}
int find_prev(f64 t) {
    if (s.empty()) return 0;
    auto it = s.lower_bound(make_pair(t - EPS, 0));
    if (it == s.begin()) it = s.end();
    return it --, it->second;
}
void insert(int i) {
    a[i].x -= o.x, a[i].y -= o.y;
    if (abs(a[i].x) < EPS && abs(a[i].y) < EPS) return (void) ++ ans1;
    f64 awi = aw[i] = atan2(a[i].y, a[i].x);
    int ii = find_this(awi);
    ii = ii && abs(awi - aw[ii]) < EPS;
    s.insert(make_pair(awi, i));
    if (s.size() <= 1 || ii) return;
    int il = find_prev(awi), ir = find_next(awi);
    f64 awl = aw[il] <= awi ? aw[il] : aw[il] - PI * 2;
    f64 awr = aw[ir] >= awi ? aw[ir] : aw[ir] + PI * 2;
    ans3 += (il == ir ? max(awi - awl, awr - awi) > PI : (awi - awl > PI) + (awr - awi > PI)) - (awr - awl > PI);
    int ic = find_this(awi + PI);
    ic = ic ? ic : find_this(awi - PI);
    f64 awc = aw[ic] > awi ? aw[ic] : aw[ic] + PI * 2;
    ans2 += (ic && abs(awc - awi - PI) < EPS);
}
void erase(int i) {
    if (abs(a[i].x) < EPS && abs(a[i].y) < EPS) return (void) -- ans1;
    f64 awi = aw[i];
    s.erase(make_pair(awi, i));
    int ii = find_this(awi);
    ii = ii && abs(awi - aw[ii]) < EPS;
    if (s.size() == 0 || ii) return;
    int il = find_prev(awi), ir = find_next(awi);
    f64 awl = aw[il] <= awi ? aw[il] : aw[il] - PI * 2;
    f64 awr = aw[ir] >= awi ? aw[ir] : aw[ir] + PI * 2;
    if (awi - awl < EPS || awr - awi < EPS) return;
    ans3 -= (il == ir ? max(awi - awl, awr - awi) > PI : (awi - awl > PI) + (awr - awi > PI)) - (awr - awl > PI);
    int ic = find_this(awi + PI);
    ic = ic ? ic : find_this(awi - PI);
    f64 awc = aw[ic] > awi ? aw[ic] : aw[ic] + PI * 2;
    ans2 -= (ic && abs(awc - awi - PI) < EPS);
}
int main() {
    read(o), Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        read_token() == 'A' ? 
        read(a[++ N]), insert(N) : 
        erase(read_int());
        printf("%d\n", ans1 ? 1 : ans2 ? 2 : !ans3 ? 3 : 0);
    }
    return 0;
}