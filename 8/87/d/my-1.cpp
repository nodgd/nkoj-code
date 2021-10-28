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
    // if (l == 1 && r == E) printf("    segment_modify: ml=%d, mr=%d, mh=%d\n", ml, mr, mh);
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

string to_string(p32 &p) {
    return "(" + to_string(p.first) + "," + to_string(p.second) + ")";
}
template<typename Ty>
string to_string(vector<Ty> &v) {
    string res = "[";
    for (int i = 0; i < (int)v.size(); i ++) {
        if (i > 0) res += " ";
        res += to_string(v[i]);
    }
    res += "]";
    return res;
}

void solve(int day, int rt, vector<p32> &players) {
    // printf("solve: day=%d, rt=%d, players=%s\n", day, rt, to_string(players).c_str());
    // fflush(stdout);

    // 每个运动员走P-1步，找出删边相关的节点
    // printf("<1>\n");
    int Enow = segment_query_cnt(1, 1, E, 1, E);
    auto next_kth_edge = [&] (int i, int k) {
        int rk = segment_query_cnt(1, 1, E, 1, i);
        rk = (rk + k - 1) % Enow + 1;
        return segment_query_pos(1, 1, E, rk);
    };
    for (auto &p: players) {
        // printf("    p.first=%d, ", p.first);
        p.first = next_kth_edge(p.first, P - 1);
        // printf("%d\n", p.first);
    }

    // 给删除的边记录答案，从线段树上删除这些边，提取下端点并去重
    // printf("<2>\n");
    vector<int> e_rm, ver;
    ver.push_back(rt);
    for (auto p: players) {
        int x = e[p.first][0], y = e[p.first][1];
        int z = x == fath[y] ? y : x;
        // printf("    x=%d,y=%d,z=%d\n", x, y, z);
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
    // printf("ver=%s\n", to_string(ver).c_str());

    // 将删边相关的节点建立简化版虚树
    // printf("<3>\n");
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
            // printf("anc[%d]=%d\n", i, anc[i]);
        }
        s.push(i);
    }

    // 将运动员划分到每个连通块
    // printf("<4>\n");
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
    // printf("vplayers=%s\n", to_string(vplayers).c_str());
    // fflush(stdout);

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
        // printf("<5-%d>\n", i);
        auto &vpi = vplayers[i];
        if (!vpi.size()) continue;
        hide_all(i, 1);
        Enow = segment_query_cnt(1, 1, E, 1, E);
        // printf("    Enow=%d\n", Enow);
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
    // printf("back day=%d\n", day);
}

int main() {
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
    // for (int i = 1; i <= N; i ++) {
    //     printf("i=%d, fath=%d, ep=%d,%d\n", i, fath[i], ep[i][0], ep[i][1]);
    // }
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
        printf("%d %d\n", bt[i], bp[i]);
    }
    for (int i = 2; i <= N; i ++) {
        printf("%d %d\n", ct[i], cp[i]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}