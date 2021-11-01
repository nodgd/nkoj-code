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

char wb[BUFFER_SIZE], *wp = wb;
inline void write_flush() {
    fwrite(wb, 1, wp - wb, stdout);
    wp = wb;
}
inline void write_char(char c) {
    *wp ++ = c;
    if (wp == wb + BUFFER_SIZE) {
        write_flush();
    }
}
inline void write_int(int x) {
    if (x == 0) {
        write_char('0');
    } else if (x < 0) {
        write_char('-');
        x = -x;
    }
    static char b[32], i;
    for (i = 1; x; i ++) {
        b[i] = x % 10 + '0';
        x /= 10;
    }
    for (i --; i; i --) {
        write_char(b[i]);
    }
}

typedef pair<int,int> p32;
const int MAX_N = 250000 + 5;
const int MAX_SEG = 1 << 20 | 5;

int N, M, P;
int fath[MAX_N], son[MAX_N], bro[MAX_N];
int E, e[MAX_N << 1][2], ep[MAX_N][2];
int bf[MAX_N], bp[MAX_N], bt[MAX_N], ct[MAX_N], cp[MAX_N];
struct SegmentNode {
    int cnt, hide;
} node[MAX_SEG];

void dfs(int u) {
    for (int v = son[u]; v; v = bro[v]) {
        E ++, e[E][0] = u, e[E][1] = v;
        ep[v][0] = E;
        dfs(v);
        E ++, e[E][0] = v, e[E][1] = u;
        ep[v][1] = E;
    }
}
void segment_update(int i) {
    SegmentNode &a = node[i], &b = node[i << 1], &c = node[i << 1 | 1];
    a.cnt = b.cnt * !b.hide + c.cnt * !c.hide;
}
void segment_build(int i, int l, int r) {
    node[i].cnt = r - l + 1;
    if (l < r) {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
    }
}
void segment_modify(int i, int l, int r, int ml, int mr, int mh) {
    if (ml > mr) return;
    if (ml <= l && r <= mr) {
        node[i].hide += mh;
        return;
    }
    int mid = l + r >> 1;
    if (ml <= mid) {
        segment_modify(i << 1, l, mid, ml, mr, mh);
    }
    if (mid + 1 <= mr) {
        segment_modify(i << 1 | 1, mid + 1, r, ml, mr, mh);
    }
    segment_update(i);
}
int segment_query_cnt(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr || node[i].hide) {
        return node[i].cnt * !node[i].hide;
    }
    int mid = l + r >> 1, res = 0;
    if (ql <= mid) {
        res += segment_query_cnt(i << 1, l, mid, ql, qr);
    }
    if (mid + 1 <= qr) {
        res += segment_query_cnt(i << 1 | 1, mid + 1, r, ql, qr);
    }
    return res;
}
int segment_query_pos(int i, int l, int r, int qk) {
    if (l == r) {
        return l;
    }
    int mid = l + r >> 1, lc = node[i << 1].cnt * !node[i << 1].hide;
    if (qk <= lc) {
        return segment_query_pos(i << 1, l, mid, qk);
    } else {
        return segment_query_pos(i << 1 | 1, mid + 1, r, qk - lc);
    }
}

void solve(int day, int rt, vector<p32> &players) {
    // 每个运动员走P-1步，找出删边相关的节点
    int Enow = segment_query_cnt(1, 1, E, 1, E);
    auto next_kth_edge = [&] (int i, int k) {
        int rk = segment_query_cnt(1, 1, E, 1, i);
        rk = (rk + k - 1) % Enow + 1;
        return segment_query_pos(1, 1, E, rk);
    };
    for (auto &p: players) {
        p.first = next_kth_edge(p.first, P - 1);
    }

    // 给删除的边记录答案，从线段树上删除这些边，提取下端点并去重
    vector<int> e_rm, ver;
    ver.push_back(rt);
    for (auto p: players) {
        int x = e[p.first][0], y = e[p.first][1];
        int z = x == fath[y] ? y : x;
        if (cp[z]) continue;
        ver.push_back(z);
        cp[z] = p.second;
        ct[z] = day;
        segment_modify(1, 1, E, ep[z][0], ep[z][0], 1);
        segment_modify(1, 1, E, ep[z][1], ep[z][1], 1);
        e_rm.push_back(ep[z][0]);
        e_rm.push_back(ep[z][1]);
    }
    auto cmp_by_ep0 = [] (int i, int j) {
        return ep[i][0] < ep[j][0];
    };
    sort(ver.begin(), ver.end(), cmp_by_ep0);
    ver.resize(unique(ver.begin(), ver.end()) - ver.begin());

    // 将删边相关的节点建立简化版虚树
    stack<int> s;
    vector<vector<int>> son;
    vector<int> anc;
    son.resize(ver.size());
    anc.resize(ver.size());
    for (int i = 0; i < (int)ver.size(); i ++) {
        for (; s.size() && ep[ver[s.top()]][1] < ep[ver[i]][0]; s.pop());
        if (s.size()) {
            son[s.top()].push_back(i);
            anc[i] = s.top();
        }
        s.push(i);
    }

    // 将运动员划分到每个连通块
    vector<vector<p32>> vplayers;
    vplayers.resize(ver.size());
    auto get_id_in_ver = [&] (int v) {
        return lower_bound(ver.begin(), ver.end(), v, cmp_by_ep0) - ver.begin();
    };
    for (auto p: players) {
        int x = e[p.first][0], y = e[p.first][1];
        if (x == fath[y]) {
            vplayers[get_id_in_ver(y)].push_back(p);
        } else {
            vplayers[anc[get_id_in_ver(x)]].push_back(p);
        }
    }

    // 枚举每个连通块：如果还有边，计算每个运动员的下1步，去重后递归处理；如果没有边，记录这些运动员的答案
    auto hide_all = [&] (int i, int ty) {
        segment_modify(1, 1, E, 1, ep[ver[i]][0], ty);
        segment_modify(1, 1, E, ep[ver[i]][1], E, ty);
        for (int j: son[i]) {
            segment_modify(1, 1, E, ep[ver[j]][0], ep[ver[j]][1], ty);
        }
    };
    auto unique_first = [] (vector<p32> &v) {
        sort(v.begin(), v.end());
        vector<p32> t;
        for (auto &p: v) {
            if (t.empty() || p.first != t.back().first) {
                t.push_back(p);
            } else {
                bf[p.second] = t.back().second;
            }
        }
        v.swap(t);
        sort(v.begin(), v.end(), [] (const p32 &a, const p32 &b) {
            return a.second < b.second;
        });
    };
    for (int i = 0; i < (int) ver.size(); i ++) {
        auto &vpi = vplayers[i];
        if (!vpi.size()) continue;
        hide_all(i, 1);
        Enow = segment_query_cnt(1, 1, E, 1, E);
        if (Enow) {
            for (auto &p: vpi) {
                p.first = next_kth_edge(p.first, 1);
            }
            unique_first(vpi);
            solve(day + 1, ver[i], vpi);
        } else {
            for (auto p: vpi) {
                bt[p.second] = day;
                bp[p.second] = e[p.first][1];
            }
        }
        hide_all(i, -1);
    }

    // 线段树上恢复被删除的边
    for (int i: e_rm) {
        segment_modify(1, 1, E, i, i, -1);
    }
}

int main() {
    // freopen("run.in", "r", stdin);
    // freopen("run.out", "w", stdout);
    N = read_int();
    M = read_int();
    P = read_int();
    for (int i = 2; i <= N; i ++) {
        fath[i] = read_int();
    }
    for (int i = N; i >= 2; i --) {
        bro[i] = son[fath[i]];
        son[fath[i]] = i;
    }
    dfs(1);
    ep[1][0] = 0, ep[1][1] = E + 1;
    segment_build(1, 1, E);
    vector<p32> p;
    for (int i = 1; i <= M; i ++) {
        int x = read_int(), y = read_int();
        p.push_back(make_pair(x == fath[y] ? ep[y][0] : ep[x][1], i));
        bf[i] = i;
    }
    solve(1, 1, p);
    for (int i = 1; i <= M; i ++) {
        if (bf[i] != i) {
            bt[i] = bt[bf[i]];
            bp[i] = bp[bf[i]];
        }
        write_int(bt[i]), write_char(' ');
        write_int(bp[i]), write_char('\n');
    }
    for (int i = 2; i <= N; i ++) {
        write_int(ct[i]), write_char(' ');
        write_int(cp[i]), write_char('\n');
    }
    write_flush();
    return 0;
}